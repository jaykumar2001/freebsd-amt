import argparse, struct, binascii

parser = argparse.ArgumentParser(description="Assemble meshcmd binary for FreeBSD")
parser.add_argument("--binary", default="meshagent_freebsd_x86-64",
                    help="Path to meshagent base binary")
parser.add_argument("--script", default="meshcmd/patches/meshcmd.js",
                    help="Path to patched meshcmd.js")
parser.add_argument("--output", default="meshcmd_freebsd_x86-64",
                    help="Output binary path")
args = parser.parse_args()

GUID = binascii.unhexlify("B996015880544A19B7F7E9BE44914C18")
with open(args.binary, "rb") as f: binary = f.read()
with open(args.script, "rb") as f: script = f.read()
if binary[-16:] == GUID:
    old_len = struct.unpack(">I", binary[-20:-16])[0]
    binary = binary[:-(old_len + 20)]
result = binary + script + struct.pack(">I", len(script)) + GUID
with open(args.output, "wb") as f: f.write(result)
print("Done: %d bytes" % len(result))
