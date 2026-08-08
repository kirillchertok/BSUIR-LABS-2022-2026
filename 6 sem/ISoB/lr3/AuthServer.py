import socket
import pickle
import os
import time
from ConfigData import USERS, TGT_LIFETIME, TGS_KEY
from Utils import encrypt, generate_key


class AuthServer():
    def error(self, msg):
        return {"status": "FAIL", "message": msg}

    def start_server(self):
        server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        server.bind(("localhost", 9001))
        server.listen(5)
        print("Authentication server is running")

        while True:
            conn, _ = server.accept()
            self.handle_client(conn)

    def handle_client(self, conn):
        data = pickle.loads(conn.recv(1024))
        print(f"\nReceived data: {data}")

        if "user" not in data:
            conn.send(pickle.dumps(self.error("Invalid request format")))
            conn.close()
            return

        username = data["user"]
        response = self.error("User not found")

        if username in USERS:
            response = self.generate_tgt(username, USERS[username])

        conn.send(pickle.dumps(response))

    def generate_tgt(self, username, password):
        user_key = generate_key(password)
        session_key = os.urandom(16)
        tgt_data = {
            "user": username,
            "created_at": int(time.time()),
            "valid_for": TGT_LIFETIME,
            "session_key": session_key
        }
        encrypted_tgt = encrypt(pickle.dumps(tgt_data), TGS_KEY)
        encrypted_session_key = encrypt(session_key, user_key)
        print(f"\nGenerated TGT for {username}\n")
        return {"status": "SUCCESS", "tgt": encrypted_tgt, "session_key": encrypted_session_key}


if __name__ == "__main__":
    server = AuthServer()
    server.start_server()