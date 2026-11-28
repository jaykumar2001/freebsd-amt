import struct, binascii
BINARY = "/tmp/MeshAgent/meshagent_freebsd_x86-64"
SCRIPT = "/tmp/MeshAgent/modules/meshcmd.js"
OUTPUT = "/tmp/MeshAgent/meshcmd_freebsd_x86-64"
GUID = binascii.unhexlify("B996015880544A19B7F7E9BE44914C18")
with open(BINARY, "rb") as f: binary = f.read()
with open(SCRIPT, "rb") as f: script = f.read()
if binary[-16:] == GUID:
    old_len = struct.unpack(">I", binary[-20:-16])[0]
    binary = binary[:-(old_len + 20)]
result = binary + script + struct.pack(">I", len(script)) + GUID
with open(OUTPUT, "wb") as f: f.write(result)
print("Done: %d bytes" % len(result))
