#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <string>
#include <memory>
#include <functional>

#include "dom/document.h"
#include "html/html_host_parser.h"
#include "rendering/box_model.h"
#include "rendering/profiler_overlay.h"
#include "painting/box_decoration.h"
#include "bridge/ui_command.h"
#include "include/core/SkCanvas.h"
#include "include/core/SkSurface.h"
#include "include/core/SkStream.h"
#include "include/core/SkImage.h"
#include "include/core/SkFontMgr.h"
#include "include/encode/SkPngEncoder.h"
#include "include/ports/SkTypeface_win.h"

namespace comet {

class CometApp {
public:
    static CometApp& getInstance();

    void init();
    bool loadHTMLFile(const std::string& filepath);
    void loadSampleDOM();
    bool exportSnapshot(const std::string& outputPath, int width, int height, const std::string& htmlPath = "", float scrollY = 0.0f);

    int runWindow(HINSTANCE hInstance, int nCmdShow, const std::string& title, const std::string& initialHtml = "", bool enableOpenerToolbar = false);

    std::shared_ptr<Document> getDocument() { return m_document; }
    std::string getCurrentHtmlPath() const { return m_currentHtmlPath; }

private:
    CometApp();
    ~CometApp() = default;

    std::shared_ptr<Document> m_document;
    sk_sp<SkFontMgr> m_fontMgr;
    sk_sp<SkSurface> m_surface;
    std::string m_currentHtmlPath;
    bool m_enableOpenerToolbar{false};
    HWND m_hwnd{NULL};
    HWND m_btnOpen{NULL};
    HWND m_btnProfiler{NULL};
    bool m_layoutDirty{true};
    float m_lastLayoutWidth{0.0f};
    float m_lastLayoutHeight{0.0f};

    void markLayoutDirty() { m_layoutDirty = true; }

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    void onPaint(HWND hwnd);
    void openFileDialog(HWND hwnd);
};

} // namespace comet
