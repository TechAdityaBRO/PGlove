package com.pglove.browser

import android.annotation.SuppressLint
import android.app.Activity
import android.content.Context
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.net.Uri
import android.os.Bundle
import android.view.Gravity
import android.view.KeyEvent
import android.view.View
import android.view.inputmethod.EditorInfo
import android.view.inputmethod.InputMethodManager
import android.webkit.SafeBrowsingResponse
import android.webkit.WebChromeClient
import android.webkit.WebResourceRequest
import android.webkit.WebView
import android.webkit.WebViewClient
import android.widget.Button
import android.widget.EditText
import android.widget.LinearLayout
import android.widget.ProgressBar
import android.widget.TextView
import android.widget.Toast

class MainActivity : Activity() {
    private lateinit var browser: WebView
    private lateinit var address: EditText
    private lateinit var progress: ProgressBar
    private lateinit var pageTitle: TextView
    private val homeUrl = "https://www.google.com"

    @SuppressLint("SetJavaScriptEnabled")
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.statusBarColor = Color.rgb(12, 18, 29)
        window.navigationBarColor = Color.rgb(12, 18, 29)
        buildInterface()
        browser.settings.apply {
            javaScriptEnabled = true
            domStorageEnabled = true
            databaseEnabled = false
            allowFileAccess = false
            allowContentAccess = false
            javaScriptCanOpenWindowsAutomatically = false
            setSupportMultipleWindows(false)
            mixedContentMode = android.webkit.WebSettings.MIXED_CONTENT_NEVER_ALLOW
            mediaPlaybackRequiresUserGesture = true
            loadsImagesAutomatically = true
            setSupportZoom(true)
            builtInZoomControls = true
            displayZoomControls = false
            safeBrowsingEnabled = true
        }
        browser.webViewClient = object : WebViewClient() {
            override fun shouldOverrideUrlLoading(view: WebView, request: WebResourceRequest): Boolean {
                return request.url.scheme !in listOf("http", "https")
            }
            override fun onPageStarted(view: WebView, url: String, favicon: android.graphics.Bitmap?) {
                address.setText(url)
                progress.visibility = View.VISIBLE
                pageTitle.text = "Loading…"
            }
            override fun onPageFinished(view: WebView, url: String) {
                address.setText(url)
                progress.visibility = View.GONE
                pageTitle.text = view.title?.take(48) ?: "PGlove"
            }
            override fun onSafeBrowsingHit(view: WebView, request: WebResourceRequest, threatType: Int, callback: SafeBrowsingResponse) {
                callback.backToSafety(true)
                Toast.makeText(this@MainActivity, "Unsafe page blocked", Toast.LENGTH_SHORT).show()
            }
        }
        browser.webChromeClient = WebChromeClient()
        if (savedInstanceState != null) browser.restoreState(savedInstanceState) else browser.loadUrl(homeUrl)
    }

    private fun buildInterface() {
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(12, 18, 29))
        }
        val header = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            setPadding(dp(12), dp(10), dp(12), dp(8))
            setBackgroundColor(Color.rgb(20, 29, 43))
        }
        val brand = TextView(this).apply {
            text = "P"
            textSize = 19f
            typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER
            setTextColor(Color.rgb(10, 20, 34))
            background = rounded(Color.rgb(119, 169, 255), 13)
        }
        header.addView(brand, LinearLayout.LayoutParams(dp(38), dp(38)))
        address = EditText(this).apply {
            hint = "Search or enter address"
            textSize = 14f
            singleLine = true
            setTextColor(Color.WHITE)
            setHintTextColor(Color.rgb(151, 165, 185))
            setPadding(dp(13), 0, dp(10), 0)
            background = rounded(Color.rgb(34, 45, 62), 18)
            imeOptions = EditorInfo.IME_ACTION_GO
            setSelectAllOnFocus(true)
            setOnEditorActionListener { _, action, event ->
                if (action == EditorInfo.IME_ACTION_GO || event?.keyCode == KeyEvent.KEYCODE_ENTER) {
                    navigate(address.text.toString()); true
                } else false
            }
        }
        header.addView(address, LinearLayout.LayoutParams(0, dp(42), 1f).apply {
            leftMargin = dp(10); rightMargin = dp(8)
        })
        header.addView(makeButton("Go") { navigate(address.text.toString()) }, LinearLayout.LayoutParams(dp(48), dp(40)))
        root.addView(header)

        progress = ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal).apply { visibility = View.GONE }
        root.addView(progress, LinearLayout.LayoutParams(-1, dp(2)))
        pageTitle = TextView(this).apply {
            text = "PGlove"
            textSize = 12f
            setTextColor(Color.rgb(166, 181, 202))
            setPadding(dp(16), dp(7), dp(16), dp(7))
            maxLines = 1
        }
        root.addView(pageTitle)
        browser = WebView(this).apply { setBackgroundColor(Color.WHITE) }
        root.addView(browser, LinearLayout.LayoutParams(-1, 0, 1f))

        val controls = LinearLayout(this).apply {
            gravity = Gravity.CENTER
            orientation = LinearLayout.HORIZONTAL
            setPadding(dp(8), dp(5), dp(8), dp(5))
            setBackgroundColor(Color.rgb(20, 29, 43))
        }
        controls.addView(makeButton("‹") { if (browser.canGoBack()) browser.goBack() })
        controls.addView(makeButton("›") { if (browser.canGoForward()) browser.goForward() })
        controls.addView(makeButton("↻") { browser.reload() })
        controls.addView(makeButton("Home") { browser.loadUrl(homeUrl) })
        root.addView(controls)
        setContentView(root)
    }

    private fun navigate(raw: String) {
        val input = raw.trim()
        if (input.isEmpty()) return
        val destination = when {
            input.startsWith("https://", true) || input.startsWith("http://", true) -> input
            input.contains(' ') || !input.contains('.') -> "https://www.google.com/search?q=" + Uri.encode(input)
            else -> "https://$input"
        }
        address.setText(destination)
        val imm = getSystemService(Context.INPUT_METHOD_SERVICE) as InputMethodManager
        imm.hideSoftInputFromWindow(address.windowToken, 0)
        browser.loadUrl(destination)
    }

    private fun makeButton(label: String, action: () -> Unit) = Button(this).apply {
        text = label
        textSize = 13f
        isAllCaps = false
        setTextColor(Color.rgb(235, 242, 252))
        background = rounded(Color.rgb(42, 56, 77), 12)
        setPadding(dp(8), 0, dp(8), 0)
        setOnClickListener { action() }
    }
    private fun rounded(color: Int, radius: Int) = GradientDrawable().apply {
        setColor(color); cornerRadius = dp(radius).toFloat()
    }
    private fun dp(value: Int) = (value * resources.displayMetrics.density).toInt()

    override fun onSaveInstanceState(outState: Bundle) {
        browser.saveState(outState)
        super.onSaveInstanceState(outState)
    }
    @Deprecated("Deprecated in Java")
    override fun onBackPressed() {
        if (::browser.isInitialized && browser.canGoBack()) browser.goBack() else super.onBackPressed()
    }
    override fun onDestroy() {
        if (::browser.isInitialized) {
            browser.stopLoading()
            browser.webChromeClient = null
            browser.webViewClient = WebViewClient()
            browser.destroy()
        }
        super.onDestroy()
    }
}
