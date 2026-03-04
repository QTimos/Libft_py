# libft.py
# libft file where the Libft class that wraps the libft 
#!/usr/env python3
from ctypes import *
import os

class Libft:
    def __init__(self):
        self._pkg_dir = os.path.dirname(__file__)
        self._lib_path = os.path.join(self._pkg_dir, "libft.so")
        self.libft_func = CDLL(self._lib_path)
        if not os.path.exists(self._lib_path):
            raise ImportError(f"Could not find libft.so at {_lib_path}")

    def ft_atoi(self, number: str) -> int:
        self.libft_func.ft_atoi.argtypes = [c_char_p]
        self.libft_func.ft_atoi.restype= c_int
        return self.libft_func.ft_atoi(bytes(number, encoding='ascii'))

    def ft_strlen(self, string: str) -> int:
        self.libft_func.ft_strlen.argtypes = [c_char_p]
        self.libft_func.ft_strlen.restype = c_int
        return self.libft_func.ft_strlen(bytes(string, encoding='ascii'))

    def ft_bzero(self, buf: object, n: int) -> None:
        if (n < 0):
            raise ValueError("n must be a positive integer")
        self.libft_func.ft_bzero.argtypes = [c_void_p, c_size_t]
        self.libft_func.ft_bzero.restype = None
        self.libft_func.ft_bzero(buf, n)

    def ft_putstr_fd(self, string: str, fd: int) -> None:
        self.libft_func.ft_putstr_fd.argtypes = [c_char_p, c_int]
        self.libft_func.ft_putstr_fd.restype = None
        self.libft_func.ft_putstr_fd(bytes(string, encoding='ascii'), fd)

    def ft_calloc(self, nmemb: int, size: int) -> object:
        if (nmemb < 0 or size < 0):
            raise ValueError("n must be a positive integer")
        self.libft_func.ft_calloc.argtypes = [c_size_t, c_size_t]
        self.libft_func.ft_calloc.restype = c_void_p
        return self.libft_func.ft_calloc(nmemb, size)

    def ft_free(self, ptr: object) -> None:
        self.libft_func.ft_free.argtypes = c_void_p
        self.libft_func.ft_free.restype = None
        self.libft_func.ft_free(ptr)
