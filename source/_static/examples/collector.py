#!/usr/bin/env python3
# collector.py — run: python3 collector.py
import json, socket, datetime
HOST, PORT = '::', 56830
seen = set()  # demo-only, lost on restart

sock = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
sock.bind((HOST, PORT))
print(f'Collector listening on IPv6 UDP {PORT}', flush=True)

while True:
    data, peer = sock.recvfrom(2048)
    try:
        msg = json.loads(data.decode('utf-8'))
        node = msg['node_id']
        seq = msg['seq']
        if (not isinstance(node, str) or len(node) > 64 or
            not isinstance(seq, int) or isinstance(seq, bool) or
            seq < 0 or msg.get('schema') != 1):
            continue
        key = (node, seq)
        if key not in seen:
            msg['collector_utc'] = datetime.datetime.now(
                datetime.timezone.utc).isoformat()
            with open('telemetry.jsonl', 'a', encoding='utf-8') as f:
                f.write(json.dumps(msg) + '\n')
            seen.add(key)
        ack = {'schema': 1, 'node_id': node, 'seq': seq,
               'status': 'accepted'}
        sock.sendto(json.dumps(ack).encode(), peer)
    except (UnicodeError, ValueError, KeyError, TypeError):
        continue
