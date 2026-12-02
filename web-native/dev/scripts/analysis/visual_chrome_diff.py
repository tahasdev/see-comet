import os
import shutil
import subprocess


def find_chrome():
    return (
        os.environ.get("CHROME_BIN")
        or shutil.which("chrome")
        or shutil.which("google-chrome")
        or "chrome"
    )


def capture_visual_comparison(html_path, out_dir="debug", width=1200, height=800):
    os.makedirs(out_dir, exist_ok=True)
    base_name = os.path.splitext(os.path.basename(html_path))[0]

    chrome_bin = find_chrome()
    chrome_png = os.path.abspath(os.path.join(out_dir, f"chrome_{base_name}.png"))
    abs_html = os.path.abspath(html_path)

    # 1. Capture Chrome Headless Screenshot
    chrome_cmd = [
        chrome_bin,
        "--headless=new",
        "--disable-gpu",
        "--hide-scrollbars",
        f"--window-size={width},{height}",
        f"--screenshot={chrome_png}",
        abs_html,
    ]
    subprocess.run(chrome_cmd, capture_output=True, timeout=10)

    # ... (Engine snapshot capture & pixel diff pipeline omitted in public showcase)
