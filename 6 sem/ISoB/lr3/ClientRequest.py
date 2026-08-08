import socket
import pickle
import time
from Utils import encrypt, decrypt, generate_key
from ConfigData import AUTHENTICATOR_LIFETIME

def print_step(type):
    print("-" * 30)
    print(f"{type} part", end=" ")


def check_response(response):
    if response['status'] != "SUCCESS":
        print("-> [ERROR]: " + response["message"])
        print("-" * 30)
        print("Access denied\n")
        return False
    print("-> [OK]")
    return True


def send_request(port, data):
    client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client.connect(("localhost", port))
    client.send(pickle.dumps(data))
    response = pickle.loads(client.recv(1024))
    client.close()
    return response


def create_auth(username, session_key):
    auth = {'user': username, 'timestamp': int(time.time()), 'lifetime': AUTHENTICATOR_LIFETIME}
    return encrypt(pickle.dumps(auth), session_key)


def run_client():
    username = input("Enter username: ")
    password = input("Enter password: ")

    print(f"\nClient {username} trying to get access")
    print("-" * 30)
    print(f"Authentication part", end=" ")

    as_response = send_request(9001, {"user": username})

    if not check_response(as_response):
        return

    tgt, encrypted_session_key = as_response["tgt"], as_response["session_key"]

    user_key = generate_key(password)
    session_key = decrypt(encrypted_session_key, user_key)
    encrypted_auth = create_auth(username, session_key)

    print(f"Ticket Granting part", end=" ")

    tgs_response = send_request(9002, {"tgt": tgt, "auth": encrypted_auth, "service": "some_service"})

    if not check_response(tgs_response):
        return

    service_ticket, encrypted_session_key = tgs_response["ticket"], tgs_response["session_key"]
    new_session_key = decrypt(encrypted_session_key, session_key)
    encrypted_auth = create_auth(username, new_session_key)

    print(f"Service part", end=" ")

    service_response = send_request(9003, {"ticket": service_ticket, "auth": encrypted_auth})

    check_response(service_response)
    if service_response['status'] == 'SUCCESS':
        print('-' * 30)
        print(f"{service_response['message']}\n")


if __name__ == "__main__":
    run_client()