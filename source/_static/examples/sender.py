#!/usr/bin/env python3
# sender.py — run: python3 sender.py <collector_ipv6>
import json, socket, sys, time

if len(sys.argv) != 2:
    raise SystemExit('usage: python3 sender.py <collector_ipv6>')
server = sys.argv[1]
sock = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
sock.settimeout(3.0)

for seq in range(1, 6):
    msg = {'schema': 1, 'node_id': 'meter-04',
           'seq': seq, 'uptime_ms': int(time.monotonic()*1000),
           'voltage_v': 229.7, 'current_a': 3.12,
           'power_w': 683.9, 'quality': 'valid'}
    payload = json.dumps(msg, separators=(',', ':')).encode()
    sent = time.monotonic()
    sock.sendto(payload, (server, 56830))
    try:
        raw, address = sock.recvfrom(2048)
        reply = json.loads(raw.decode())
        if (reply.get('node_id') == msg['node_id'] and
            reply.get('seq') == seq and
            reply.get('status') == 'accepted'):
            print(seq, 'ACK', round(1000*(time.monotonic()-sent), 1), 'ms')
        else:
            print(seq, 'unexpected reply')
    except (socket.timeout, ValueError, UnicodeError):
        print(seq, 'timeout / invalid ACK')
    time.sleep(1)
sock.close()
