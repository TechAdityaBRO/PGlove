package com.pglove.browser

import android.annotation.SuppressLint
import android.app.Activity
import android.app.DownloadManager
import android.content.Context
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.net.Uri
import android.os.Bundle
import android.os.Environment
import android.view.Gravity
import android.view.KeyEvent
import android.view.View
import android.view.inputmethod.EditorInfo
import android.view.inputmethod.InputMethodManager
import android.webkit.CookieManager
import android.webkit.URLUtil
import android.webkit.WebChromeClient
import android.webkit.WebResourceRequest
import android.webkit.WebView
import android.webkit.WebViewClient
import android.widget.Button
import android.widget.EditText
import android.widget.FrameLayout
import android.widget.HorizontalScrollView
import android.widget.LinearLayout
import android.widget.ProgressBar
import android.widget.TextView
import android.widget.Toast

class MainActivity : Activity() {
    private data class BrowserTab(
        val id: Int,
        val webView: WebView,
        var pendingUrl: String?
    )

    private val tabs = mutableListOf<BrowserTab>()
    private var nextTabId = 1
    private var activeTabId: Int? = null

    private lateinit var address: EditText
    private lateinit var progress: ProgressBar
    private lateinit var pageTitle: TextView
    private lateinit var tabStrip: LinearLayout
    private lateinit var browserContainer: FrameLayout

    private val homeUrl = "https://www.google.com"

    private val activeTab: BrowserTab?
        get() = tabs.firstOrNull { it.id == activeTabId }

    @SuppressLint("SetJavaScriptEnabled")
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.statusBarColor = Color.rgb(9, 11, 17)
        window.navigationBarColor = Color.rgb(9, 11, 17)
        buildInterface()

        val restoredUrls = savedInstanceState?.getStringArrayList("tab_urls")
        if (!restoredUrls.isNullOrEmpty()) {
            restoredUrls.forEachIndexed { index, url ->
                createTab(url, switchTo = index == ((savedInstanceState?.getInt("active_tab", 0) ?: 0)))
            }
            if (activeTab == null) selectTab(tabs.first().id)
        } else {
            createTab(homeUrl)
        }
    }

    private fun buildInterface() {
        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.rgb(9, 11, 17))
        }

        val header = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            setPadding(dp(12), dp(10), dp(12), dp(8))
            setBackgroundColor(Color.rgb(17, 21, 31))
        }

        val brand = TextView(this).apply {
            text = "P"
            textSize = 19f
            typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER
            setTextColor(Color.WHITE)
            background = rounded(Color.rgb(105, 83, 205), 13)
        }
        header.addView(brand, LinearLayout.LayoutParams(dp(38), dp(38)))

        address = EditText(this).apply {
            hint = "Search or enter address"
            textSize = 14f
            setSingleLine(true)
            setTextColor(Color.WHITE)
            setHintTextColor(Color.rgb(145, 154, 174))
            setPadding(dp(13), 0, dp(10), 0)
            background = rounded(Color.rgb(29, 35, 49), 18)
            imeOptions = EditorInfo.IME_ACTION_GO
            setSelectAllOnFocus(true)
            setOnEditorActionListener { _, action, event ->
                if (action == EditorInfo.IME_ACTION_GO ||
                    event?.keyCode == KeyEvent.KEYCODE_ENTER
                ) {
                    navigate(address.text.toString())
                    true
                } else false
            }
        }
        header.addView(address, LinearLayout.LayoutParams(0, dp(42), 1f).apply {
            leftMargin = dp(10)
            rightMargin = dp(8)
        })
        header.addView(makeButton("Go") { navigate(address.text.toString()) },
            LinearLayout.LayoutParams(dp(48), dp(40)))
        root.addView(header)

        tabStrip = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            gravity = Gravity.CENTER_VERTICAL
            setPadding(dp(8), dp(5), dp(8), dp(5))
            setBackgroundColor(Color.rgb(13, 16, 24))
        }
        val tabScroll = HorizontalScrollView(this).apply {
            isHorizontalScrollBarEnabled = false
            addView(tabStrip)
        }
        root.addView(tabScroll, LinearLayout.LayoutParams(-1, dp(48)))

        progress = ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal).apply {
            visibility = View.GONE
            max = 100
        }
        root.addView(progress, LinearLayout.LayoutParams(-1, dp(2)))

        pageTitle = TextView(this).apply {
            text = "New tab"
            textSize = 12f
            setTextColor(Color.rgb(166, 177, 198))
            setPadding(dp(16), dp(7), dp(16), dp(7))
            maxLines = 1
        }
        root.addView(pageTitle)

        browserContainer = FrameLayout(this)
        root.addView(browserContainer, LinearLayout.LayoutParams(-1, 0, 1f))

        val controls = LinearLayout(this).apply {
            gravity = Gravity.CENTER
            orientation = LinearLayout.HORIZONTAL
            setPadding(dp(7), dp(5), dp(7), dp(5))
            setBackgroundColor(Color.rgb(17, 21, 31))
        }
        controls.addView(makeButton("‹") {
            activeTab?.webView?.let { if (it.canGoBack()) it.goBack() }
        })
        controls.addView(makeButton("›") {
            activeTab?.webView?.let { if (it.canGoForward()) it.goForward() }
        })
        controls.addView(makeButton("↻") { activeTab?.webView?.reload() })
        controls.addView(makeButton("Home") { activeTab?.webView?.loadUrl(homeUrl) })
        controls.addView(makeButton("＋ Tab") { createTab(homeUrl) })
        controls.addView(makeButton("Close") { closeActiveTab() })
        root.addView(controls)
        setContentView(root)
    }

    @SuppressLint("SetJavaScriptEnabled")
    private fun createTab(initialUrl: String?, switchTo: Boolean = true) {
        val webView = WebView(this).apply {
            setBackgroundColor(Color.WHITE)
            settings.apply {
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
                if (android.os.Build.VERSION.SDK_INT >= android.os.Build.VERSION_CODES.O) {
                    safeBrowsingEnabled = true
                }
            }
        }

        val tab = BrowserTab(nextTabId++, webView, initialUrl)
        tabs.add(tab)
        browserContainer.addView(webView, FrameLayout.LayoutParams(-1, -1))

        webView.webViewClient = object : WebViewClient() {
            override fun shouldOverrideUrlLoading(
                view: WebView,
                request: WebResourceRequest
            ): Boolean {
                return request.url.scheme !in listOf("http", "https", "about")
            }

            override fun onPageStarted(
                view: WebView,
                url: String,
                favicon: android.graphics.Bitmap?
            ) {
                if (activeTabId == tab.id) {
                    address.setText(url)
                    progress.progress = 0
                    progress.visibility = View.VISIBLE
                    pageTitle.text = "Loading…"
                }
                refreshTabStrip()
            }

            override fun onPageFinished(view: WebView, url: String) {
                if (activeTabId == tab.id) {
                    address.setText(url)
                    progress.visibility = View.GONE
                    pageTitle.text = view.title?.take(64) ?: "PGlove"
                }
                refreshTabStrip()
            }
        }

        webView.webChromeClient = object : WebChromeClient() {
            override fun onProgressChanged(view: WebView, newProgress: Int) {
                if (activeTabId == tab.id) {
                    progress.progress = newProgress
                    progress.visibility = if (newProgress >= 100) View.GONE else View.VISIBLE
                }
            }

            override fun onReceivedTitle(view: WebView, title: String?) {
                if (activeTabId == tab.id) pageTitle.text = title?.take(64) ?: "PGlove"
                refreshTabStrip()
            }
        }

        webView.setDownloadListener { url, userAgent, contentDisposition, mimeType, _ ->
            enqueueDownload(url, userAgent, contentDisposition, mimeType)
        }

        refreshTabStrip()
        if (switchTo) selectTab(tab.id)
    }

    private fun selectTab(id: Int) {
        val selected = tabs.firstOrNull { it.id == id } ?: return
        activeTabId = id
        tabs.forEach { tab ->
            if (tab.id == id) {
                tab.webView.visibility = View.VISIBLE
                tab.webView.onResume()
            } else {
                // Hidden WebViews keep their page state, but pausing them stops
                // unnecessary background rendering and related activity.
                tab.webView.onPause()
                tab.webView.visibility = View.GONE
            }
        }
        address.setText(selected.webView.url ?: selected.pendingUrl ?: "")
        pageTitle.text = selected.webView.title?.take(64) ?: "New tab"
        progress.visibility = View.GONE
        refreshTabStrip()

        // Restored background tabs stay idle until the user opens them. This
        // avoids starting several page loads at once during app startup.
        selected.pendingUrl?.let { url ->
            selected.pendingUrl = null
            selected.webView.loadUrl(url)
        }
    }

    private fun closeActiveTab() {
        val selected = activeTab ?: return
        val oldIndex = tabs.indexOf(selected)
        tabs.remove(selected)
        disposeTab(selected)

        if (tabs.isEmpty()) {
            activeTabId = null
            createTab(homeUrl)
        } else {
            val next = tabs[(oldIndex - 1).coerceAtLeast(0).coerceAtMost(tabs.lastIndex)]
            selectTab(next.id)
        }
        refreshTabStrip()
    }

    private fun disposeTab(tab: BrowserTab) {
        browserContainer.removeView(tab.webView)
        tab.webView.apply {
            onPause()
            stopLoading()
            webChromeClient = null
            webViewClient = WebViewClient()
            removeAllViews()
            destroy()
        }
    }

    private fun refreshTabStrip() {
        if (!::tabStrip.isInitialized) return
        tabStrip.removeAllViews()
        tabs.forEachIndexed { index, tab ->
            val label = tab.webView.title?.take(14)?.ifBlank { null } ?: "Tab ${index + 1}"
            val item = LinearLayout(this).apply {
                orientation = LinearLayout.HORIZONTAL
                gravity = Gravity.CENTER_VERTICAL
                background = rounded(
                    if (tab.id == activeTabId) Color.rgb(43, 39, 70) else Color.rgb(25, 29, 41),
                    12
                )
            }
            val select = TextView(this).apply {
                text = label
                textSize = 12f
                maxWidth = dp(132)
                maxLines = 1
                setTextColor(if (tab.id == activeTabId) Color.WHITE else Color.rgb(183, 191, 207))
                setPadding(dp(12), dp(9), dp(5), dp(9))
                setOnClickListener { selectTab(tab.id) }
            }
            val close = TextView(this).apply {
                text = "×"
                textSize = 17f
                gravity = Gravity.CENTER
                setTextColor(Color.rgb(190, 194, 210))
                setPadding(dp(7), dp(5), dp(10), dp(5))
                contentDescription = "Close ${label}"
                setOnClickListener {
                    if (tab.id == activeTabId) closeActiveTab() else {
                        tabs.remove(tab)
                        disposeTab(tab)
                        refreshTabStrip()
                    }
                }
            }
            item.addView(select)
            item.addView(close)
            tabStrip.addView(item, LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT, dp(36)
            ).apply { rightMargin = dp(7) })
        }

        tabStrip.addView(makeButton("＋") { createTab(homeUrl) },
            LinearLayout.LayoutParams(dp(42), dp(36)))
    }

    private fun enqueueDownload(
        url: String,
        userAgent: String?,
        contentDisposition: String?,
        mimeType: String?
    ) {
        val uri = runCatching { Uri.parse(url) }.getOrNull()
        if (uri == null || uri.scheme !in listOf("http", "https")) {
            Toast.makeText(this, "Only HTTP and HTTPS downloads are supported.", Toast.LENGTH_LONG).show()
            return
        }

        val filename = DownloadNames.sanitize(
            URLUtil.guessFileName(url, contentDisposition, mimeType)
        )
        try {
            val request = DownloadManager.Request(uri).apply {
                setTitle(filename)
                setDescription("Downloading with PGlove")
                setNotificationVisibility(
                    DownloadManager.Request.VISIBILITY_VISIBLE_NOTIFY_COMPLETED
                )
                setAllowedOverMetered(true)
                setAllowedOverRoaming(false)
                if (!mimeType.isNullOrBlank()) setMimeType(mimeType)
                if (!userAgent.isNullOrBlank()) addRequestHeader("User-Agent", userAgent)
                CookieManager.getInstance().getCookie(url)?.let {
                    addRequestHeader("Cookie", it)
                }

                // Android 10+ can write to the public Downloads collection
                // without broad storage permissions. Older versions use the
                // app-specific Downloads directory instead.
                if (android.os.Build.VERSION.SDK_INT >= android.os.Build.VERSION_CODES.Q) {
                    setDestinationInExternalPublicDir(Environment.DIRECTORY_DOWNLOADS, filename)
                } else {
                    setDestinationInExternalFilesDir(
                        this@MainActivity,
                        Environment.DIRECTORY_DOWNLOADS,
                        filename
                    )
                }
            }
            val manager = getSystemService(DOWNLOAD_SERVICE) as DownloadManager
            manager.enqueue(request)
            Toast.makeText(this, "Download started: $filename", Toast.LENGTH_LONG).show()
        } catch (error: Exception) {
            Toast.makeText(
                this,
                "Could not start download: ${error.message ?: "unknown error"}",
                Toast.LENGTH_LONG
            ).show()
        }
    }

    private fun navigate(raw: String) {
        val input = raw.trim()
        if (input.isEmpty()) return
        val destination = when {
            input.startsWith("https://", true) || input.startsWith("http://", true) -> input
            input.contains(' ') || !input.contains('.') ->
                "https://www.google.com/search?q=" + Uri.encode(input)
            else -> "https://$input"
        }
        address.setText(destination)
        val imm = getSystemService(Context.INPUT_METHOD_SERVICE) as InputMethodManager
        imm.hideSoftInputFromWindow(address.windowToken, 0)
        activeTab?.webView?.loadUrl(destination)
    }

    private fun makeButton(label: String, action: () -> Unit) = Button(this).apply {
        text = label
        textSize = 12f
        isAllCaps = false
        setTextColor(Color.rgb(235, 239, 249))
        background = rounded(Color.rgb(34, 39, 54), 12)
        setPadding(dp(7), 0, dp(7), 0)
        setOnClickListener { action() }
    }

    private fun rounded(color: Int, radius: Int) = GradientDrawable().apply {
        setColor(color)
        cornerRadius = dp(radius).toFloat()
    }

    private fun dp(value: Int) = (value * resources.displayMetrics.density).toInt()

    override fun onSaveInstanceState(outState: Bundle) {
        outState.putStringArrayList(
            "tab_urls",
            ArrayList(tabs.map { it.webView.url ?: it.pendingUrl ?: homeUrl })
        )
        outState.putInt("active_tab", tabs.indexOfFirst { it.id == activeTabId }.coerceAtLeast(0))
        super.onSaveInstanceState(outState)
    }

    @Deprecated("Deprecated in Java")
    override fun onBackPressed() {
        val view = activeTab?.webView
        if (view != null && view.canGoBack()) view.goBack() else super.onBackPressed()
    }

    override fun onPause() {
        // Pause every WebView when PGlove leaves the foreground. This avoids
        // background page animation and geolocation work while preserving tabs.
        tabs.forEach { it.webView.onPause() }
        super.onPause()
    }

    override fun onResume() {
        super.onResume()
        // Only the visible tab resumes; background tabs remain paused.
        tabs.forEach { tab ->
            if (tab.id == activeTabId) tab.webView.onResume()
            else tab.webView.onPause()
        }
    }

    override fun onDestroy() {
        tabs.toList().forEach(::disposeTab)
        tabs.clear()
        super.onDestroy()
    }
}
