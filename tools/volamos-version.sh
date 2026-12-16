#!/bin/bash
# SPDX-License-Identifier: 0BSD
#
# Print the version of the volamos in the PATH, as "git describe --tags" of
# the checkout it was built in: the 68030, 68040 and 68060 timings change
# between releases, and "volamos --version" prints only the release.
#
# The binary has to be in its checkout's target directory, or a link to it.
# Fails when it is older than the last change of the checkout's HEAD, as
# the version would then be of a newer volamos than the one that runs.

set -Eeuo pipefail
trap 'echo "$0: line $LINENO: $BASH_COMMAND failed" >&2' ERR

volamos=$(realpath "$(command -v volamos)")
checkout=$(git -C "$(dirname "$volamos")" rev-parse --show-toplevel)

# The time of the last checkout, pull or commit.
head_time=$(git -C "$checkout" log -g -1 --date=unix --format=%gd | sed 's/.*{\(.*\)}/\1/')
if [ "$(stat -c %Y "$volamos")" -lt "$head_time" ]; then
    echo "$volamos is older than the checkout's HEAD: rebuild it" >&2
    exit 1
fi

echo "volamos $(git -C "$checkout" describe --tags --dirty)"
