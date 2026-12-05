#!/bin/sh
LANGUAGE="${1:-en_US}"
WORDLIST="${XDG_DATA_HOME}/hspell-${LANGUAGE}"

if [ ! -f "${WORDLIST}" ];then
    DIC="/usr/share/hunspell/${LANGUAGE}.dic"
    AFF="/usr/share/hunspell/${LANGUAGE}.aff"

    unmunch "$DIC" "$AFF" 2>/dev/null \
    | awk '
      NR==FNR { if (FNR>1) { split($0,p,"/"); r[++n]=p[1] } ; next }
      $0==r[i+1] { if (line!="") print line; line=$0; i++; next }
      { line = line "\t" $0 }
      END { print line }
    ' "$DIC" - > "${WORDLIST}"
fi

fuzzel \
    --tabs=1 \
    --dmenu \
    --accept-nth=1 \
    --match-mode=fuzzy \
    -p '' \
    --lines 16 \
< "${WORDLIST}" \
| ifne wl-copy --type 'text/plain;charset=utf-8' --trim-newline
