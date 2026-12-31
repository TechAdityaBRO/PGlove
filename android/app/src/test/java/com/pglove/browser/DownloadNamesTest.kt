package com.pglove.browser

import org.junit.Assert.assertEquals
import org.junit.Assert.assertTrue
import org.junit.Test

class DownloadNamesTest {
    @Test
    fun stripsUnixAndWindowsPathComponents() {
        assertEquals("invoice.pdf", DownloadNames.sanitize("../../invoice.pdf"))
        assertEquals("report.pdf", DownloadNames.sanitize("C:\\private\\report.pdf"))
    }

    @Test
    fun replacesReservedAndControlCharacters() {
        assertEquals("report_final_.pdf", DownloadNames.sanitize("report:final?.pdf"))
        assertEquals("bad_name.txt", DownloadNames.sanitize("bad\u0000name.txt"))
    }

    @Test
    fun fallsBackForEmptyNamesAndLimitsLength() {
        assertEquals("download", DownloadNames.sanitize("..."))
        assertTrue(DownloadNames.sanitize("a".repeat(300)).length <= 180)
    }
}
