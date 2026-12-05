#!/bin/sh
set -eu

OUTDIR=${OUTDIR:-/var/db/diskinfo}
umask 027

for PART in "$@";do
    [ -b "$PART" ] || continue
    blkid "$PART" > /dev/null || continue

    BASE="${PART##*/}"
    NAME="`blkid -o value -s UUID $PART`"
    FSTYPE="`blkid -o value -s TYPE $PART`"
    [ -z "$FSTYPE" ] && continue
    if [ "$FSTYPE" = "linux_raid_member" ];then
        NAME="`blkid -o value -s UUID_SUB $PART`"
    fi
    [ -z "$NAME" ] && continue

    echo "$NAME   $BASE  $FSTYPE"

    DIR="$OUTDIR/PART/$NAME"
    LNK="$OUTDIR/$BASE"

    test -L $LNK && unlink $LNK
    mkdir -m750 -p "$DIR"
    ln -sf PART/$NAME $LNK

    blkid -o json "$PART" > $DIR/blkid
    lsblk --inverse --paths "$PART" > $DIR/lsblk


    case "$FSTYPE" in
    ext4)
        dumpe2fs -b "$PART" | zstd > $DIR/bad.zst 2>/dev/null
        dumpe2fs -g "$PART" | zstd > $DIR/csv.zst 2>/dev/null
        dumpe2fs -h "$PART"        > $DIR/nfo     2>/dev/null
        ;;
    btrfs)
        btrfs inspect-internal dump-super -af "$PART" | zstd > $DIR/sup.zst
        btrfs device stats "$PART"       > $DIR/btr-devstats
        btrfs filesystem show "$PART"    > $DIR/btr-fsshow
        btrfs scrub status "$PART"       > $DIR/btr-scrub
        ;;
    linux_raid_member)
        mdadm --examine "$PART" > $DIR/mdexam
        ;;
    # FIXME:
    # xfs_info / xfs_db -r -c sb -c p
    # dump.f2fs
    # ntfsinfo -m
    # dump.exfat
    esac

    lsblk "$PART" --noheadings --inverse --list --paths -o TYPE,NAME \
    | while read ptype pname;do
        case "$ptype" in
        raid[0-9]*|part)
            if cryptsetup isLuks "$pname" >/dev/null 2>&1;then
                echo isluks:$pname
                cryptsetup luksDump "$pname" > $DIR/luks
            fi
            ;;
        esac

        case "$ptype" in
        raid[0-9]*)
            if mdadm --detail --test "$pname" >/dev/null 2>&1;then
                echo israid:$pname
                mdadm --detail "$pname" > $DIR/raid
            fi
            ;;
        esac
    done

    touch "$DIR"
done
