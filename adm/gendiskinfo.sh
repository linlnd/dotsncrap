#!/bin/sh
set -eu

OUTDIR=${OUTDIR:-/var/db/diskinfo}
umask 027

nobanner() {
    sed '0,/^=== START OF /d'
}
for DISK in "$@";do
    [ -b "$DISK" ] || continue
    BASE="${DISK##*/}"
    NAME=`hdparm -I $DISK | awk '/Serial.Number:/ {print $3}' | sed 's/[^[:alnum:]]//g'`
    if [ -z "$NAME" ];then
        NAME=`smartctl -i $DISK | awk '/^Serial.Number/ {print $3}'`
    fi
    if [ -z "$NAME" ];then
        NAME="${BASE}-noid"
    fi
    echo "$NAME   $BASE"

    LNK="$OUTDIR/${BASE}"
    DIR="$OUTDIR/DISK/$NAME"
    YR_DIR="$DIR/`date +%Y`"
    WK_FILE="$YR_DIR/`date +%V`"

    test -L $LNK && unlink $LNK
    mkdir -m750 -p "$YR_DIR"
    ln -sf DISK/$NAME $LNK

    udevadm info --query=property --name=$DISK > $DIR/udev
    sfdisk -d $DISK > $DIR/fdisk
    gdisk  -l $DISK > $DIR/gdisk
    hdparm -I $DISK > $DIR/hdparm
    lsblk -JO $DISK | zstd > $DIR/lsblk.jzst
    blkid -o json ${DISK}* > $DIR/blkid || true
    smartctl -l error     ${DISK%%n[0-9]} | nobanner > $DIR/smart.err
    smartctl -l selftest  ${DISK%%n[0-9]} | grep -vF 'Interrupted (host reset)' | nobanner > $DIR/smart.log
    smartctl -x           $DISK | nobanner > $DIR/smart
    smartctl -A -f hex,id $DISK | nobanner > "${WK_FILE}.hex"
    ln -f "${WK_FILE}.hex" "$DIR/smart.hex"

    find -L "$DIR" -type l -delete

    lsblk --noheadings "$DISK" -o 'KNAME,UUID' \
    | while read c_name c_uuid; do
        if [ -n "$c_uuid" ];then
            ln -T -fs "$OUTDIR/PART/$c_uuid" "$DIR/part-$c_name"
        fi
    done

    touch "$DIR"
done
