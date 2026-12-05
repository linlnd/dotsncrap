#!/bin/bash

CORNER="$1"
MARGIN="${2:-0}"

get_output_size() {
    if [ -n "$SWAYSOCK" ];then
        swaymsg -r -t get_workspaces | jq '.[] | select(.focused) | (.rect.width, .rect.height)'
    elif [ -n "$NIRI_SOCKET" ];then
        niri msg -j focused-output | jq .logical.width,.logical.height
    fi
}

get_current_win() {
    if [ -n "$SWAYSOCK" ];then
        swaymsg -t get_tree \
        | jq -r '
            ..
            | select(.type?)
            | select(.focused == true)
            | (
                .type=="floating_con",
                .window_rect.width  + 2*.current_border_width,
                .window_rect.height + 2*.current_border_width
            )
            '
    elif [ -n "$NIRI_SOCKET" ];then
        niri msg -j focused-window \
        | jq '.is_floating,.layout.tile_size.[]' | cut -d. -f1
    fi
}

{
    read -r OUT_W;
    read -r OUT_H;
} < <(get_output_size)

{
    read -r IS_FLOATING
    read -r WIN_W
    read -r WIN_H
} < <(get_current_win)

if [ "$IS_FLOATING" != "true" ]; then
    exit 1
fi

case "$CORNER" in
    NW|nw)
        X=$MARGIN
        Y=$MARGIN
        ;;
    NE|ne)
        X=$((OUT_W - WIN_W - MARGIN))
        Y=$MARGIN
        ;;
    SW|sw)
        X=$MARGIN
        Y=$((OUT_H - WIN_H - MARGIN))
        ;;
    SE|se)
        X=$((OUT_W - WIN_W - MARGIN))
        Y=$((OUT_H - WIN_H - MARGIN))
        ;;
    C|c)
        X=$((OUT_W/2 - $WIN_W/2))
        Y=$((OUT_H/2 - $WIN_H/2))
        ;;
    *)
        echo "Invalid corner: $CORNER"
        exit 1
        ;;
esac

#echo "$OUT_W $OUT_H   $WIN_W $WIN_H   $X $Y"


if [ -n "$SWAYSOCK" ];then
    swaymsg move position "$X" px "$Y" px
elif [ -n "$NIRI_SOCKET" ];then
    niri msg action move-floating-window -x "$X" -y "$Y"
fi

