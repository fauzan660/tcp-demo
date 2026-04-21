import socket

HOST = "127.0.0.1"
PORT = 12345

s = socket.socket()

s.connect((HOST, PORT))

user = input("Enter the user you would like to get data of: ")

s.send(user.encode())


print(s.recv(1024).decode())

s.close()
