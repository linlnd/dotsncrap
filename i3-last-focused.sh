#!/bin/sh
MSGCMD="swaymsg"
[ -n "$I3SOCK" ] && MSGCMD="i3-msg"

id=$($MSGCMD -t get_tree | jq -f /dev/fd/9 9<<'EOF'
[ .. | objects | select(.type == "workspace" and any(..; .focused? == true)) ][0]
| [ recurse(.nodes[]?, .floating_nodes[]?) | select(.pid or .window) ]
| map(select(.focused | not))
| max_by(.ftime)
| .id
EOF
)

[ "$id" != null ] || exit 0
case $1 in
s|swap|--swap)
    ARG="swap container with con_id $id" ;;
*)
    ARG="[con_id=$id] focus" ;;
esac
$MSGCMD "$ARG" >/dev/null
