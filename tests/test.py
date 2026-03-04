#!/usr/bin/env python3
from libft_py import *
from ctypes import *

def main() -> None:
    # print(ft_atoi("--1337"))
    msg = "Hello world!\n"
    buf = create_string_buffer(bytes(msg, encoding='ascii'), ft_strlen(msg))
    print(f"Before ft_bzero ==> {buf.raw}")
    ft_bzero(buf, 1)
    print(f"After ft_bzero ==> {buf.raw}")

if __name__ == "__main__":
    main()
