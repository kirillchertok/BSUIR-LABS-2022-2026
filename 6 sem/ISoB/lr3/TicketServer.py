import socket
import os
import pickle
import time
from ConfigData import TGS_KEY, SERVICE_KEY, SERVICE_TICKET_LIFETIME
from Utils import encrypt, decrypt


class TicketServer():
    def error(self, msg):
        return {"status": "FAIL", "message": msg}

    def start_server(self):
        server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        server.bind(("localhost", 9002))
        server.listen(5)
        print("Ticket server is running")

        while True:
            conn, _ = server.accept()
            self.handle_client(conn)

    def handle_client(self, conn):
        data = pickle.loads(conn.recv(1024))
        print(f"\nReceived data: {data}")
        
        encrypted_tgt, encrypted_auth, service = data["tgt"], data["auth"], data["service"]

        try:
            tgt = pickle.loads(decrypt(encrypted_tgt, TGS_KEY))

            if int(time.time()) > tgt["created_at"] + tgt["valid_for"]:
                response = self.error("TGT expired")
            else:
                response = self.verify_auth(encrypted_auth, tgt["session_key"], tgt["user"], service)
        except Exception as e:
            print(f"\nTGT decryption error: {e}\n")
            response = self.error("Invalid TGT")
        finally:
            conn.send(pickle.dumps(response))
            conn.close()

    def verify_auth(self, encrypted_auth, session_key, username, service):
        try:
            auth = pickle.loads(decrypt(encrypted_auth, session_key))
            if int(time.time()) > auth["timestamp"] + auth["lifetime"]:
                return self.error("Auth expired")
            elif username != auth["user"]:
                return self.error("Invalid auth")
            return self.create_service_ticket(session_key, username, service)
        except Exception as e:
            print(f"\nAuth decryption error: {e}\n")
        return self.error("Invalid auth")

    def create_service_ticket(self, session_key, username, service):
        try:
            new_session_key = os.urandom(16)
            ticket = {
                "user": username,
                "service": service,
                "created_at": int(time.time()),
                "valid_for": SERVICE_TICKET_LIFETIME,
                "session_key": new_session_key
            }
            encrypted_ticket = encrypt(pickle.dumps(ticket), SERVICE_KEY)
            encrypted_session_key = encrypt(new_session_key, session_key)
            print(f"\nGenerated ticket for {username}\n")
            return {"status": "SUCCESS", "ticket": encrypted_ticket, "session_key": encrypted_session_key}
        except Exception as e:
            print(f"\nTicket creation error: {e}\n")
        return self.error("Ticket creation failed")


if __name__ == "__main__":
    server = TicketServer()
    server.start_server()