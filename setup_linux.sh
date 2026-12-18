#!/usr/bin/env bash
set -e

KB_DIR="$HOME/.config/Code/User"
KB_FILE="$KB_DIR/keybindings.json"
mkdir -p "$KB_DIR"

python3 - << 'EOF'
import json, os, re

kb_file = os.path.expanduser("~/.config/Code/User/keybindings.json")
new_bindings = [
    {"key": "f5", "command": "workbench.action.tasks.runTask", "args": "CP: Run (Terminal)", "when": "editorLangId == cpp"},
    {"key": "ctrl+f5", "command": "workbench.action.tasks.runTask", "args": "CP: Run (File Output)", "when": "editorLangId == cpp"}
]

existing = []
if os.path.exists(kb_file):
    with open(kb_file, "r") as f:
        cleaned = re.sub(r'^\s*//.*$', '', f.read(), flags=re.MULTILINE).strip()
        if cleaned:
            existing = json.loads(cleaned)

existing.extend(new_bindings)
with open(kb_file, "w") as f:
    json.dump(existing, f, indent=4)
EOF

echo "Setup complete! Open the folder in VS Code and press F5 on any .cpp file."
