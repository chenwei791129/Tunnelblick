#!/usr/bin/env bash
# Map an upstream Tunnelblick release tag to the fork's release version.
#   upstream-version.sh v10.1beta06   -> 10.1.0-beta.6.fork.1
#   upstream-version.sh --self-test
set -euo pipefail

to_version() {
  local re='^v([0-9]+)\.([0-9]+)(beta([0-9]+))?$'
  if [[ ! $1 =~ $re ]]; then
    echo "not an upstream release tag: $1" >&2
    return 1
  fi
  local version="${BASH_REMATCH[1]}.${BASH_REMATCH[2]}.0"
  if [[ -n ${BASH_REMATCH[4]} ]]; then
    version+="-beta.$((10#${BASH_REMATCH[4]})).fork.1"
  else
    version+="-fork.1"
  fi
  echo "$version"
}

self_test() {
  local tag want got
  while read -r tag want; do
    got=$(to_version "$tag")
    [[ $got == "$want" ]] || { echo "FAIL $tag: got $got, want $want" >&2; return 1; }
  done <<'CASES'
v10.1beta06 10.1.0-beta.6.fork.1
v10.1beta10 10.1.0-beta.10.fork.1
v10.1 10.1.0-fork.1
CASES
  # vX.Y.Z only exists on upstream's stable branch, never on main.
  for tag in v10.0.3 v3.7.4a v1.8-Uninstaller 10.1; do
    if to_version "$tag" 2>/dev/null; then
      echo "FAIL $tag: accepted" >&2
      return 1
    fi
  done
  echo "self-test passed"
}

if [[ ${1:-} == --self-test ]]; then self_test; else to_version "$1"; fi
