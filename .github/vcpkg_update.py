"""Enter a released version into the vcpkg registry of this repository (folders ports/ and versions/).

    python .github/vcpkg_update.py X.Y.Z

Called by the workflow release.yml after the release. The tag vX.Y.Z must be on GitHub, because the port
contains the checksum of its source archive. The changes are staged, not committed.
"""

import hashlib
import json
import re
import subprocess
import sys
import urllib.request
from pathlib import Path

REPO = "ThorstenBrach/SRCI_CLIENT_CPP"
PORT = "srci-client"
ROOT = Path(__file__).resolve().parent.parent
PORTFILE = ROOT / "ports" / PORT / "portfile.cmake"
MANIFEST = ROOT / "ports" / PORT / "vcpkg.json"
BASELINE = ROOT / "versions" / "baseline.json"
VERSIONS = ROOT / "versions" / "s-" / f"{PORT}.json"


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, check=True, capture_output=True, text=True).stdout.strip()


def write_json(path: Path, data: dict) -> None:
    path.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8", newline="\n")


def main() -> None:
    if len(sys.argv) != 2 or not re.fullmatch(r"\d+(\.\d+)+", sys.argv[1]):
        sys.exit(__doc__)
    version = sys.argv[1]
    with urllib.request.urlopen(f"https://github.com/{REPO}/archive/v{version}.tar.gz") as response:
        sha512 = hashlib.sha512(response.read()).hexdigest()

    portfile = PORTFILE.read_text(encoding="utf-8")
    versions = json.loads(VERSIONS.read_text(encoding="utf-8"))
    entry = next((e for e in versions["versions"] if e["version"] == version), None)
    if entry:
        # an entry is never changed: users have its checksum
        if sha512 not in git("show", f"{entry['git-tree']}:portfile.cmake"):
            sys.exit(f"{version} is already in the registry with another checksum: the tag v{version} was moved")
        print(f"{version} is already in the registry")
        return

    portfile, count = re.subn(r"SHA512 [0-9a-f]{128}", f"SHA512 {sha512}", portfile)
    if count != 1:
        sys.exit(f"{count} checksums in {PORTFILE}, expected 1")
    PORTFILE.write_text(portfile, encoding="utf-8", newline="\n")
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    manifest["version"] = version
    manifest.pop("port-version", None)
    write_json(MANIFEST, manifest)

    # vcpkg finds a version by the git tree of its port folder
    git("add", "ports")
    tree = git("write-tree", f"--prefix=ports/{PORT}/")
    versions["versions"].insert(0, {"git-tree": tree, "version": version, "port-version": 0})
    write_json(VERSIONS, versions)
    baseline = json.loads(BASELINE.read_text(encoding="utf-8"))
    baseline["default"][PORT] = {"baseline": version, "port-version": 0}
    write_json(BASELINE, baseline)
    git("add", "versions")
    print(f"{version} entered, SHA512 {sha512}")


if __name__ == "__main__":
    main()
