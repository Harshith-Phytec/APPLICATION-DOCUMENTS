#!/usr/bin/env python3
import csv, sys, statistics

rows = list(csv.DictReader(open(sys.argv[1],
                              newline="", encoding="utf-8")))
total, latencies, missing = len(rows), [], 0
for row in rows:
    try:
        tx = float(row["send_ms"])
        rx = float(row["recv_ms"])
        latencies.append(rx - tx)
    except (ValueError, KeyError, TypeError):
        missing += 1

print("packets_sent:", total)
print("packets_received:", len(latencies))
print("not_received:", missing)
if total:
    print("delivery_percent:", round(100*len(latencies)/total, 2))
if latencies:
    print("mean_latency_ms:", round(statistics.mean(latencies), 2))
    print("max_latency_ms:", round(max(latencies), 2))
