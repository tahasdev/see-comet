#include "comet_app.h"
#include "rendering/render_config.h"
#include <iostream>
#include <sstream>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR lpCmdLine,
                   int nCmdShow) {
  std::string argStr = lpCmdLine ? lpCmdLine : "";
  std::string targetHtml = "";

  std::stringstream ss(argStr);
  std::string token;
  while (ss >> token) {
    if (token == "--light" || token == "--low-mem") {
      comet::RenderConfig::setProfile(comet::RenderProfile::Light);
    } else if (!token.empty() && token.front() != '-') {
      targetHtml = token;
    }
  }

  return comet::CometApp::getInstance().runWindow(
      hInstance, nCmdShow, "Comet Web Engine - Live W3C & Skia GPU Runner",
      targetHtml,
      false // Standard runner mode
  );
}

int main(int argc, char *argv[]) {
  for (int i = 1; i < argc; ++i) {
    if (std::string(argv[i]) == "--light" ||
        std::string(argv[i]) == "--low-mem") {
      comet::RenderConfig::setProfile(comet::RenderProfile::Light);
    }
  }

  if (argc >= 2 && std::string(argv[1]) == "--snapshot") {
    std::string outPath = (argc >= 3) ? argv[2] : "snapshot.png";
    int w = (argc >= 4) ? std::stoi(argv[3]) : 1024;
    int h = (argc >= 5) ? std::stoi(argv[4]) : 768;
    std::string htmlFile = (argc >= 6) ? argv[5] : "";
    bool ok =
        comet::CometApp::getInstance().exportSnapshot(outPath, w, h, htmlFile);
    if (ok) {
      std::cout << "Snapshot exported successfully to: " << outPath << " (" << w
                << "x" << h << ")\n";
      return 0;
    } else {
      std::cerr << "Failed to export snapshot\n";
      return 1;
    }
  }

  std::string argCombined = "";
  for (int i = 1; i < argc; ++i) {
    argCombined += std::string(argv[i]) + " ";
  }
  return WinMain(GetModuleHandle(NULL), NULL, (LPSTR)argCombined.c_str(),
                 SW_SHOW);
}
