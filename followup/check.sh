#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
bash grid98/check.sh
bash d69/reproduce.sh
bash d70/reproduce.sh "$@"
