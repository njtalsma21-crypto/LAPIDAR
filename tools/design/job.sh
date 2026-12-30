#!/bin/sh
# shares of the pictures, on a machine of their own: job.sh OUT NAME...  (the list: jobs.txt; which ones a push renders: now.txt; put together by assets.py)
set -e
cd "$(dirname "$0")"; mkdir -p "$1"; out=$1; shift
for want in "$@"; do grep "^$want " jobs.txt | while read -r name pct spp what box; do case "$name" in s_*) f=scene60.py ;; *) f=scene.py ;; esac; python3 -W ignore $f "$out/$name.exr" "$pct" "$spp" "$what" $box | grep -E "Error|Saved" | tail -2; done; done
