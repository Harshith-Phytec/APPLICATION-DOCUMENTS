# Run: python3 join_check.py captured_join.log
import sys
from pathlib import Path

content = Path(sys.argv[1]).read_text(errors="replace").lower()
tests = {
    "authentication": "authenticate" in content,
    "routing": "routing" in content,
    "operational": "operational" in content,
}
for key, found in tests.items():
    print(f"{key:16s}: {'seen' if found else 'not seen'}")
if not tests["operational"]:
    raise SystemExit("Not verified operational")
