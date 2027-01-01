import { chromium, devices } from 'playwright';
import fs from 'node:fs/promises';

const baseURL = process.env.PGLOVE_SITE_URL || 'http://127.0.0.1:4173/';
const output = process.env.PGLOVE_SCREENSHOT_DIR || 'artifacts';
await fs.mkdir(output, { recursive: true });

const browser = await chromium.launch({ headless: true });
const failures = [];
const pageErrors = [];

async function checkViewport(name, viewport) {
  const context = await browser.newContext({ ...viewport, reducedMotion: 'reduce' });
  const page = await context.newPage();
  page.on('pageerror', error => pageErrors.push(name + ': ' + error.message));
  await page.goto(baseURL, { waitUntil: 'domcontentloaded', timeout: 30000 });
  await page.locator('.pg-display').waitFor({ state: 'visible', timeout: 10000 });
  // Allow the loader's DOM-ready dismissal and any first-paint work to finish.
  await page.waitForTimeout(2200);
  const state = await page.evaluate(() => {
    const hero = document.querySelector('.pg-display');
    const loader = document.querySelector('#loader');
    const rect = hero?.getBoundingClientRect();
    const style = hero ? getComputedStyle(hero) : null;
    return {
      title: hero?.innerText?.replace(/\s+/g, ' ').trim() || '',
      heroVisible: !!hero && !!rect && rect.width > 0 && rect.height > 0 &&
        style.display !== 'none' && style.visibility !== 'hidden' &&
        Number(style.opacity) > 0,
      loaderHidden: !loader || getComputedStyle(loader).visibility === 'hidden' ||
        Number(getComputedStyle(loader).opacity) === 0 || loader.classList.contains('done'),
      bodyTextLength: (document.body?.innerText || '').trim().length,
      viewport: { width: innerWidth, height: innerHeight },
      background: getComputedStyle(document.body).backgroundColor
    };
  });
  if (!state.heroVisible) failures.push(name + ': hero content is not visible');
  if (!state.loaderHidden) failures.push(name + ': loading overlay is still visible');
  if (!state.title.includes('The web') || !state.title.includes('reimagined')) {
    failures.push(name + ': expected hero heading is missing');
  }
  if (state.bodyTextLength < 250) failures.push(name + ': page body appears empty');
  await page.screenshot({ path: output + '/pglove-' + name + '.png', fullPage: true });
  console.log(name.toUpperCase() + ' ' + JSON.stringify(state));
  await context.close();
}

try {
  await checkViewport('desktop', { viewport: { width: 1440, height: 1000 } });
  await checkViewport('mobile', { viewport: { width: 390, height: 844 }, isMobile: true, hasTouch: true });
} finally {
  await browser.close();
}

if (pageErrors.length) failures.push(...pageErrors.map(error => 'JavaScript error: ' + error));
if (failures.length) {
  console.error('SITE RENDER CHECK FAILED');
  for (const failure of failures) console.error(' - ' + failure);
  process.exit(1);
}
console.log('PGlove site rendered successfully on desktop and mobile.');
