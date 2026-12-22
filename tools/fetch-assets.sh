#!/bin/sh
# fetch-assets.sh DIR : download the proprietary build inputs (icons, Storm's key and palette, the data tables)
# from the d2hausos-assets repository into DIR, fresh on every build. The assets repository has one branch per game
# version (v1.00 - v1.09b ...; a version whose files equal an older one's starts as a copy of that branch, so each version
# can change its own assets without touching another's); BRANCH below defaults to this version's branch, v1.09b, and
# D2_ASSETS_BRANCH names another one. DIR becomes a shallow copy of that
# branch's latest commit; a DIR that is already a copy (of any branch) is moved to it, nothing of the old branch left.
# D2_ASSETS_URL overrides the repository. The build reads DIR/<Module>/<section>/.
set -e
URL=${D2_ASSETS_URL:-https://github.com/seperaGG/d2hausos-assets.git}
BRANCH=${D2_ASSETS_BRANCH:-v1.09b}
D=$1
[ -n "$D" ] || { echo "usage: fetch-assets.sh DIR" >&2; exit 2; }
if [ ! -d "$D/.git" ]; then
	rm -rf "$D"
	git init -q "$D"
fi
if ! git -C "$D" fetch -q --depth 1 "$URL" "refs/heads/$BRANCH"; then
	st=0; git ls-remote --exit-code "$URL" "refs/heads/$BRANCH" >/dev/null 2>&1 || st=$?
	if [ $st = 2 ]; then
		echo "fetch-assets.sh: $URL has no branch $BRANCH. The files of 1.09b are those of 1.09 and 1.08: set D2_ASSETS_BRANCH=v1.08 and build again." >&2
	else
		echo "fetch-assets.sh: could not download branch $BRANCH of $URL (network?). PROP=<dir> builds with a local copy." >&2
	fi
	exit 1
fi
git -C "$D" checkout -q -f -B "$BRANCH" FETCH_HEAD
git -C "$D" clean -q -f -d -x
echo "assets: branch $BRANCH, commit $(git -C "$D" log -1 --format='%h %cd' --date=short) from $URL" >&2
