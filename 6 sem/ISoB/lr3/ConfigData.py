# Users and their passwords
USERS = {
    "client1": "pass1",
    "client2": "pass2"
}

# Salt for key generation
SALT = b'Z;\xf3\x90X\xe4X\xf5\xed`\x9b\xf6\xc9\x00\xe3\xdd'

# Keys for encryption
TGS_KEY = b'm~_\xd0\xca\xf4\xe7\x8d3\xb9\xaa\xbb\x8a\xcb\x99$'
SECRET_KEY = b'u\x8dK\x93\x0ch4\xb1c\xb4j\xe6X;\xc5\x92'
SERVICE_KEY = b'\x97\x136S\xa0p\xd9\x1cM\xb7\x06\x92\xba\xe3\xb5\xfd'

# Lifetimes for tickets and authenticators
AUTHENTICATOR_LIFETIME = 60
SERVICE_TICKET_LIFETIME = 60
TGT_LIFETIME = 60