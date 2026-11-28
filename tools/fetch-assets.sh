#!/bin/sh
# fetch-assets.sh DIR : download the proprietary build inputs (icons, Storm's key and palette, the data tables)
# from the d2hausos-assets repository into DIR, fresh on every build: a shallow clone, or, if DIR is already a
# clone, the remote's latest main. D2_ASSETS_URL overrides the repository. The build reads DIR/<Module>/<section>/.
set -e
URL=${D2_ASSETS_URL:-https://github.com/seperaGG/d2hausos-assets.git}
D=$1
[ -n "$D" ] || { echo "usage: fetch-assets.sh DIR" >&2; exit 2; }
if [ -d "$D/.git" ]; then
	git -C "$D" fetch -q --depth 1 origin main
	git -C "$D" reset -q --hard FETCH_HEAD
else
	rm -rf "$D"
	git clone -q --depth 1 "$URL" "$D"
fi
echo "assets: $(git -C "$D" log -1 --format='%h %cd' --date=short) from $URL" >&2
