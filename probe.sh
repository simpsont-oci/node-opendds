#!/bin/bash
# probe.sh <label>
D=$(cd "$(dirname "$0")" && pwd)
IP=$(ipconfig getifaddr en0)
echo "== $1 (user $(id -un), en0 $IP)"
"$D/mcast" recv "$IP" & r=$!
sleep 1
"$D/mcast" send "$IP"
if wait $r; then echo "RESULT $1: PASS"; else echo "RESULT $1: FAIL"; fi
