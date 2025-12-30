import streamlit as st
import ctypes
import os

# Load DLL correctly
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
DLL_PATH = os.path.join(BASE_DIR, "..", "build", "libsplay.dll")

splay = ctypes.CDLL(DLL_PATH)

# Define C++ function signatures
splay.insert_ip.argtypes = [ctypes.c_int]
splay.search_ip.argtypes = [ctypes.c_int]
splay.search_ip.restype = ctypes.c_int
splay.inorder.argtypes = [ctypes.c_char_p, ctypes.c_int]

# UI
st.title("IP Packet Management using Splay Tree")
st.subheader("C++ Backend + Python Frontend")

ip = st.number_input(
    "Enter last octet of IP (192.168.3.X)",
    min_value=0,
    max_value=255,
    step=1
)

if st.button("Insert IP"):
    splay.insert_ip(ip)
    st.success(f"Inserted 192.168.3.{ip}")

if st.button("Search IP"):
    packet = splay.search_ip(ip)
    if packet != -1:
        st.success(f"192.168.3.{ip} -> Data Packet: {packet}")
    else:
        st.error("IP not found")

if st.button("Show Routing Table"):
    buffer = ctypes.create_string_buffer(4096)
    splay.inorder(buffer, 4096)
    st.text(buffer.value.decode())
