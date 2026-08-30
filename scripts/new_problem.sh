#!/usr/bin/env bash
# Scaffold a new problem folder from the templates.
#
# Usage:
#   ./scripts/new_problem.sh 0006 websocket-chat-room
#
set -euo pipefail

if [ $# -ne 2 ]; then
  echo "Usage: $0 <NNNN> <kebab-case-slug>" >&2
  echo "Example: $0 0006 websocket-chat-room" >&2
  exit 1
fi

NUM="$1"
SLUG="$2"
ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROBLEM_DIR="$ROOT_DIR/problems/${NUM}-${SLUG}"

if [ -d "$PROBLEM_DIR" ]; then
  echo "Error: $PROBLEM_DIR already exists." >&2
  exit 1
fi

mkdir -p "$PROBLEM_DIR/implementations"

cp "$ROOT_DIR/templates/problem-README-template.md" "$PROBLEM_DIR/README.md"
cp "$ROOT_DIR/templates/openapi-template.yaml" "$PROBLEM_DIR/openapi.yaml"

# Replace the NNNN placeholder with the actual number/title stub.
sed -i "s/NNNN - Problem Title/${NUM} - $(echo "$SLUG" | tr '-' ' ')/" "$PROBLEM_DIR/README.md"
sed -i "s/NNNN - Problem Title/${NUM} - $(echo "$SLUG" | tr '-' ' ')/" "$PROBLEM_DIR/openapi.yaml"

echo "Created $PROBLEM_DIR"
echo "Next steps:"
echo "  1. Edit $PROBLEM_DIR/README.md"
echo "  2. Edit $PROBLEM_DIR/openapi.yaml (or delete it if the problem isn't REST-based)"
echo "  3. Add a row to docs/progress-tracker.md"
echo "  4. Create implementations/<framework>/ as you implement it"
