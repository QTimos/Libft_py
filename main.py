#!/usr/env python3
from ctypes import *

def main() -> None:
    libft = CDLL("./libft.so")
    libft.ft_atoi.argtypes = [c_char_p]
    libft.ft_atoi.restype= c_int
    print(libft.ft_atoi(b"1337"))

if __name__ == "__main__":
    main()
