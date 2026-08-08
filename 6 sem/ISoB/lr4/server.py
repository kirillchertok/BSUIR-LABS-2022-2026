import socket
import threading
from hashlib import md5
import time

class TCPServer:
    def __init__(self, host='0.0.0.0', port=9999, use_syn_cookies=True):
        self.host = host
        self.port = port
        self.use_syn_cookies = use_syn_cookies
        self.server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)

    def start(self):
        self.server_socket.bind((self.host, self.port))
        self.server_socket.listen(5)
        print(f"[*] Listening on {self.host}:{self.port}")
        
        while True:
            client_socket, addr = self.server_socket.accept()
            print(f"[*] Accepted connection from {addr[0]}:{addr[1]}")
            client_handler = threading.Thread(target=self.handle_client, args=(client_socket,))
            client_handler.start()

    def handle_client(self, client_socket):
        if self.use_syn_cookies:
            if not self.verify_handshake(client_socket):
                print("[*] Failed handshake, closing connection.")
                client_socket.close()
                return

        try:
            request = client_socket.recv(1024).decode('utf-8')
            print(f"[*] Received: {request}")
            client_socket.send(b"ACK!")
        except Exception as e:
            print(f"[!] Exception: {e}")
        finally:
            client_socket.close()

    def generate_cookie(self, client_ip, client_port, timestamp):
        key = b"secret_key" 
        data = f"{client_ip}:{client_port}:{timestamp}".encode('utf-8')
        return int(md5(key + data).hexdigest(), 16) % (2**32)

    def verify_handshake(self, client_socket):
        try:
            client_address = client_socket.getpeername()
            client_ip = client_address[0]
            client_port = client_address[1]

            timestamp = int(time.time())
            expected_cookie = self.generate_cookie(client_ip, client_port, timestamp)

            client_socket.send(f"SYN+ACK:{expected_cookie}".encode('utf-8'))

            ack_data = client_socket.recv(1024).decode('utf-8')
            if f"ACK:{expected_cookie}" in ack_data:
                print("[*] Handshake successful.")
                return True
            else:
                print("[*] Invalid ACK received.")
                return False
        except Exception as e:
            print(f"[!] Exception during handshake: {e}")
            return False


if __name__ == "__main__":
    server = TCPServer(use_syn_cookies=True) 
    server.start()