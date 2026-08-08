import socket
import pickle
import time
from ConfigData import SERVICE_KEY
from Utils import decrypt

class ServiceServer():
    def error(self, msg):
        return {"status": "FAIL", "message": msg}

    def start_server(self):
        server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        server.bind(("localhost", 9003))
        server.listen(5)
        print("Service server is running")

        while True:
            conn, _ = server.accept()
            self.handle_client(conn)

    def handle_client(self, conn):
        data = pickle.loads(conn.recv(1024))
        print(f"\nReceived data: {data}")

        encrypted_ticket, encrypted_auth = data["ticket"], data["auth"]

        try:
            ticket = pickle.loads(decrypt(encrypted_ticket, SERVICE_KEY))
            if int(time.time()) > ticket["created_at"] + ticket["valid_for"]:
                response = self.error("Ticket expired")
            else:
                response = self.verify_auth(encrypted_auth, ticket["session_key"], ticket["user"], ticket["service"])
        except Exception as e:
            print(f"\nTicket decryption error: {e}\n")
            response = {"status": "FAIL", "message": "Invalid ticket"}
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
            print(f"\nAccess granted to {service} for {username}\n")
            return {"status": "SUCCESS", "message": f"Access granted to {service} for {username}"}
        except Exception as e:
            print(f"\nAuth decryption error: {e}\n")
        return self.error("Invalid auth")


if __name__ == "__main__":
    server = ServiceServer()
    server.start_server()