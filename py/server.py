import socket
import json


IPV4 = socket.AF_INET
payload = socket.SOCK_STREAM
PORT = 12345 
HOST = "127.0.0.1"


with open("data.json", 'r') as f:
    data = json.load(f)


s = socket.socket()
s.bind((HOST, PORT))
s.listen()


c, address = s.accept()
print("Got connection from client", address)

from_client = c.recv(1024).decode()


record = data[from_client]
record_str = json.dumps(record)


c.send(record_str.encode())
c.close()






