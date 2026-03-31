#!/usr/bin/env python3
import struct

def encode_leb128(value):
    result = []
    while True:
        byte = value & 0x7F
        value >>= 7
        if value != 0:
            byte |= 0x80
        result.append(byte)
        if value == 0:
            break
    return bytes(result)

def encode_string(s):
    encoded = s.encode('utf-8')
    return encode_leb128(len(encoded)) + encoded

wasm = bytearray()
wasm.extend(b'\x00\x61\x73\x6d')
wasm.extend(struct.pack('<I', 1))

custom_name = b'metadata'
custom_content = b'version=1.0;author=test'
section_content = encode_string(custom_name.decode()) + custom_content
wasm.append(0)
wasm.extend(encode_leb128(len(section_content)))
wasm.extend(section_content)

type_section = encode_leb128(1) + encode_leb128(0x60) + encode_leb128(2) + b'\x7f\x7f' + encode_leb128(1) + b'\x7f'
wasm.append(1)
wasm.extend(encode_leb128(len(type_section)))
wasm.extend(type_section)

func_section = encode_leb128(1) + encode_leb128(0)
wasm.append(3)
wasm.extend(encode_leb128(len(func_section)))
wasm.extend(func_section)

export_section = encode_leb128(1) + encode_string('add') + b'\x00' + encode_leb128(0)
wasm.append(7)
wasm.extend(encode_leb128(len(export_section)))
wasm.extend(export_section)

code_section = encode_leb128(1) + encode_leb128(7) + encode_leb128(0) + b'\x20\x00\x20\x01\x6a\x0b'
wasm.append(10)
wasm.extend(encode_leb128(len(code_section)))
wasm.extend(code_section)

with open('test.wasm', 'wb') as f:
    f.write(wasm)

print("Created test.wasm with custom section")
