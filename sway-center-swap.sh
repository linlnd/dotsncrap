#!/bin/sh
state=${XDG_RUNTIME_DIR:?}/sway-centerswap

jq_filter=$(cat <<'EOF'
    def leaves: if (.nodes | length) == 0 then . else .nodes[] | leaves end;

    first(.. | select(.type? == "workspace") | select(any(leaves; .focused))) as $ws
    | first($ws | leaves | select(.focused)) as $sel
    | ($ws.rect.x + $ws.rect.width  / 2) as $cx
    | ($ws.rect.y + $ws.rect.height / 2) as $cy
    | ([$ws | leaves | select(.visible)]
    | min_by(pow(.rect.x + .rect.width/2 - $cx; 2) + pow(.rect.y + .rect.height/2 - $cy; 2))) as $c
    | "\($sel.id) \($c.id)"
EOF
)

read -r selected centered <<EOF
$(swaymsg -t get_tree | jq -r "$jq_filter")
EOF

[ -n "$selected" ] || exit 0

if [ "$selected" = "$centered" ]; then
    [ -r "$state" ] && read -r prev_selected prev_centered < "$state"
    if [ "$prev_selected" = "$selected" ]; then
#        rm -f "$state"
        exec swaymsg "[con_id=$selected] swap container with con_id $prev_centered"
    fi
    exit 0
fi

echo "$selected $centered" > "$state"
exec swaymsg "[con_id=$selected] swap container with con_id $centered"
