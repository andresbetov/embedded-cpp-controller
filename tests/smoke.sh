#!/bin/sh
set -eu

log=$(mktemp)
trap 'rm -f "$log"' EXIT
./controller >"$log"

awk '
BEGIN {
  n = split("\
tick=1 status=ok adc=0 temp_mC=0 duty=100 fault=none|\
tick=2 status=ok adc=757 temp_mC=9242 duty=75 fault=none|\
tick=3 status=ok adc=2048 temp_mC=22832 duty=38 fault=none|\
tick=4 status=sensor_fault adc=0 temp_mC=22832 duty=0 fault=sensor|\
tick=5 status=sensor_fault adc=0 temp_mC=22832 duty=0 fault=sensor", prefix, "|")
}
{
  lines[NR] = $0
}
END {
  if (NR != n) {
    printf "controller printed %d lines, want %d\n", NR, n > "/dev/stderr"
    exit 1
  }
  for (i = 1; i <= n; i++) {
    if (index(lines[i], prefix[i]) != 1) {
      printf "line %d mismatch\n got %s\n want prefix %s\n", i, lines[i], prefix[i] > "/dev/stderr"
      exit 1
    }
  }
}
' "$log"
