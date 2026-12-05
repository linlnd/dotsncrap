#!/bin/sh
MSGCMD="swaymsg"
[ -n "$I3SOCK" ] && MSGCMD="i3-msg"

jq_filter=$(cat <<'EOF'
    def walk_ws(ws):
        if .type? == "workspace" then
            (.name) as $w | (.nodes + .floating_nodes)[] | walk_ws($w)
        else
            if ((.pid? // 0) > 0 or .window) and (.type?|endswith("con")) then
                {ws: ws, n: .}
            else
                empty
            end,
            ((.nodes + .floating_nodes)[] | walk_ws(ws))
        end;
    walk_ws("")
    | [ .ws, .n.ftime, .n.pid, .n.id, .n.name ] | @tsv
EOF
)

awk_prog=$(cat <<'EOF'
    BEGIN {
        now = systime();
    }{
        secs = now - $2;
        if (secs < 100) {
            age = sprintf("%ds", secs);
        } else if (secs < 60 * 100) {
            age = sprintf("%dm", secs / 60);
        } else if (secs < 60 * 60 * 100) {
            age = sprintf("%dh", secs / 60 / 60);
        } else if ($2) {
            age = sprintf("%dd", secs / 60 / 60 / 24);
        } else {
            age = "-";
        }
        printf("%1s\t%4s\t%5d\t%4d\t%s\n", substr($1, 0, 1), age, $3, $4, $5);
    }
EOF
)

id=$($MSGCMD -t get_tree \
| jq -r "$jq_filter" \
| sort -rnk2 \
| awk -F '\t' "$awk_prog" \
| fuzzel --dmenu \
    --width=80 \
    --lines=20 \
    --tabs=1 \
    --accept-nth=4 \
)
[ $? -eq 0 ] && $MSGCMD "[con_id=$id] focus"
