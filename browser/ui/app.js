(() => {
  "use strict";
  const $ = (id) => document.getElementById(id);
  const status = $("status");
  const engineStatus = $("engine-status");\n\n  function detectPlatform() {\n    const platform = navigator.userAgentData?.platform || navigator.platform || "";\n    if (/mac|iphone|ipad/i.test(platform)) return "macos";\n    if (/win/i.test(platform)) return "windows";\n    if (/linux|x11/i.test(platform)) return "linux";\n    return "generic";\n  }\n  document.documentElement.dataset.platform = detectPlatform();

  function normalizeDestination(value) {
    const input = value.trim();
    if (!input) return null;
    if (/^(https?|about):/i.test(input)) return input;
    if (/^(localhost|127\.0\.0\.1)(:\d+)?([/?#].*)?$/i.test(input)) return "http://" + input;
    if (/^[\w-]+(\.[\w-]+)+(:\d+)?([/?#].*)?$/i.test(input)) return "https://" + input;
    return "https://www.google.com/search?q=" + encodeURIComponent(input);
  }

  async function navigate(value) {
    const destination = normalizeDestination(value);
    if (!destination) return;
    // The native CEF host must expose this bridge before navigation is enabled.
    const host = window.pglove;
    if (!host || typeof host.navigate !== "function") {
      status.textContent = "Native Chromium host is not connected. UI preview only; navigation is disabled.";
      engineStatus.textContent = "Engine: not connected";
      return;
    }
    try {
      await host.navigate(destination);
      $("address").value = destination;
      status.textContent = "Navigation requested.";
    } catch (error) {
      status.textContent = "Navigation failed: " + String(error);
    }
  }

  $("address-form").addEventListener("submit", (event) => {
    event.preventDefault();
    navigate($("address").value);
  });
  $("search-form").addEventListener("submit", (event) => {
    event.preventDefault();
    const value = $("search").value;
    $("address").value = value;
    navigate(value);
  });
  $("new-tab").addEventListener("click", () => {
    const host = window.pglove;
    if (host && typeof host.newTab === "function") host.newTab();
    else status.textContent = "New-tab action is waiting for the native browser host.";
  });
  $("back").addEventListener("click", () => window.pglove?.goBack?.());
  $("forward").addEventListener("click", () => window.pglove?.goForward?.());
  $("reload").addEventListener("click", () => window.pglove?.reload?.());
  if (window.pglove?.engineInfo) {
    Promise.resolve(window.pglove.engineInfo()).then((info) => {
      engineStatus.textContent = "Engine: " + info.name + " " + info.version;
      status.textContent = "Native engine connected.";
    }).catch(() => {});
  }
})();