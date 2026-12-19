"""Run the corrected C program's regression tests in a disposable Linux container."""

import subprocess
from pathlib import Path


def main():
    project = Path(__file__).resolve().parent
    source = project / "labs4-8" / "lab6"
    image = subprocess.check_output(
        ["docker", "build", "--quiet", str(source)], text=True
    ).strip()
    subprocess.run(
        [
            "docker", "run", "--rm", "--network", "none", "--read-only",
            "--tmpfs", "/tmp:rw,nosuid,nodev,mode=1777", "--cap-drop", "ALL",
            "--security-opt", "no-new-privileges", image,
        ],
        check=True,
    )


if __name__ == "__main__":
    main()
