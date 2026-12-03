#!/bin/sh
set -eu
check() { case "$1" in *"$2"*) ;; *) echo "Failed: expected $2"; exit 1;; esac; }
check "$(./ev trip 0 5 150 80)" '"minutes":332'
check "$(./ev trip 0 5 40 100)" 'No feasible route'
check "$(./ev trip 5 5 100 0)" '"minutes":0'
check "$(./ev trip 999 5 150 80)" 'Invalid city'
check "$(./ev sites 10)" '"score":137'
check "$(./ev sites 0)" '"spent":0'
check "$(./ev trip 43 2 400 50 0)" '"km":1229,"minutes":1628'
check "$(./ev trip 43 2 400 50 1)" '"km":1212,"minutes":1679'
check "$(./ev trip 43 2 400 50 2)" '"kWh":220.66'
check "$(./ev trip 0 5 40 100 2)" 'No feasible route'
echo 'Ten regression checks passed.' 
