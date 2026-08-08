import socket

def syn_flood(target_host, target_port):
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.settimeout(4)
        s.connect((target_host, target_port))
        print(f"[*] Sent SYN packet to {target_host}:{target_port}")

        syn_ack_data = s.recv(1024).decode('utf-8')
        print(f"[*] Received SYN+ACK: {syn_ack_data}")

        if "SYN+ACK:" in syn_ack_data:
            expected_cookie = syn_ack_data.split(":")[1]
            print(f"[*] Expected cookie: {expected_cookie}")

            # Отправляем ACK с cookie
            ack_message = f"ACK:{expected_cookie}"
            s.send(ack_message.encode('utf-8'))
            print(f"[*] Sent ACK: {ack_message}")

        s.close()
    except Exception as e:
        print(f"[!] Error: {e}")

if __name__ == "__main__":
    target_host = "127.0.0.1"
    target_port = 9999

    print(f"[*] Starting SYN Flood attack on {target_host}:{target_port}")
    syn_flood(target_host, target_port)