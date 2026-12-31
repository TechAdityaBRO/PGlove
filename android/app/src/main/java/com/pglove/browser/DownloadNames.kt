package com.pglove.browser

/**
 * Converts a server-provided download name into a safe single path component.
 * Directory separators and control/reserved characters are never trusted.
 */
internal object DownloadNames {
    fun sanitize(rawName: String): String {
        val leaf = rawName.substringAfterLast('/').substringAfterLast('\\')
        val cleaned = leaf.map { character ->
            if (character.isISOControl() || character in "/\\:*?\"<>|") '_' else character
        }.joinToString("")
            .trim()
            .trim('.')
            .take(180)

        return cleaned.ifBlank { "download" }
    }
}
