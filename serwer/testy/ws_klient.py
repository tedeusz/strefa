"""Maly klient WebSocket do testow serwera (bez zewnetrznych bibliotek)."""
import base64, os, socket, struct, time

class WS:
    def __init__(self, port=7777, host='127.0.0.1', xff=None, path='/', timeout=3.0):
        self.s = socket.create_connection((host, port), timeout=timeout)
        key = base64.b64encode(os.urandom(16)).decode()
        req = f'GET {path} HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: {key}\r\nSec-WebSocket-Version: 13\r\n'
        if xff: req += f'X-Forwarded-For: {xff}\r\n'
        self.s.sendall((req + '\r\n').encode())
        self.buf = b''
        head = b''
        while b'\r\n\r\n' not in head:
            d = self.s.recv(4096)
            if not d: break
            head += d
        self.head, _, self.buf = head.partition(b'\r\n\r\n')
        self.ok = self.head.startswith(b'HTTP/1.1 101')
        self.q = []
    def raw(self, b): self.s.sendall(b)
    def send_frame(self, op, payload, fin=True, mask=True, rsv=0):
        b0 = (0x80 if fin else 0) | rsv | op
        n = len(payload)
        hdr = bytes([b0])
        mb = 0x80 if mask else 0
        if n < 126: hdr += bytes([mb | n])
        elif n < 65536: hdr += bytes([mb | 126]) + struct.pack('>H', n)
        else: hdr += bytes([mb | 127]) + struct.pack('>Q', n)
        if mask:
            m = os.urandom(4)
            payload = bytes(c ^ m[i % 4] for i, c in enumerate(payload))
            hdr += m
        self.s.sendall(hdr + payload)
    def send(self, text): self.send_frame(1, text.encode())
    def _read(self, n):
        while len(self.buf) < n:
            d = self.s.recv(65536)
            if not d: raise EOFError
            self.buf += d
        r, self.buf = self.buf[:n], self.buf[n:]
        return r
    def recv(self, timeout=2.0):
        self.s.settimeout(timeout)
        try:
            h = self._read(2)
        except socket.timeout:
            return None
        op = h[0] & 15
        n = h[1] & 127
        if n == 126: n = struct.unpack('>H', self._read(2))[0]
        elif n == 127: n = struct.unpack('>Q', self._read(8))[0]
        data = self._read(n)
        if op == 1: return data.decode()
        if op == 8: raise EOFError('close')
        return ('op%d' % op, data)
    def wait(self, prefix, timeout=3.0):
        """czeka na komunikat zaczynajacy sie od prefix; zwraca tez nagromadzone inne w self.q"""
        end = time.time() + timeout
        while time.time() < end:
            for i, m in enumerate(self.q):
                if isinstance(m, str) and m.split(' ')[0] == prefix:
                    return self.q.pop(i)
            try:
                m = self.recv(max(0.05, end - time.time()))
            except EOFError:
                return None
            if m is not None: self.q.append(m)
        return None
    def drain(self, t=0.2):
        end = time.time() + t
        while time.time() < end:
            try: m = self.recv(0.05)
            except EOFError: return
            if m is not None: self.q.append(m)
    def close(self):
        try: self.s.close()
        except Exception: pass
