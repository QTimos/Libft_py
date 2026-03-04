# __init__.py
# init file to expose libft elements
from .wrapper import Libft

lib = Libft()
ft_atoi     = lib.ft_atoi
ft_strlen   = lib.ft_strlen
ft_bzero    = lib.ft_bzero
ft_putstr_fd= lib.ft_putstr_fd
ft_calloc   = lib.ft_calloc
