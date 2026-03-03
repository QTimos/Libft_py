CC = cc
FLAGS = -Wall -Werror -Wextra 
MEMFLAG = -fsanitize=address -g
MANDATORY = ft_memset.c \
	    ft_bzero.c \
	    ft_memcpy.c \
	    ft_memmove.c \
	    ft_memchr.c \
	    ft_memcmp.c \
	    ft_strlen.c \
	    ft_strlcpy.c \
	    ft_strlcat.c \
	    ft_strchr.c \
	    ft_strrchr.c \
	    ft_strnstr.c \
	    ft_strncmp.c \
	    ft_atoi.c \
	    ft_isalpha.c \
	    ft_isdigit.c \
	    ft_isalnum.c \
	    ft_isascii.c \
	    ft_isprint.c \
	    ft_toupper.c \
	    ft_tolower.c \
	    ft_calloc.c \
	    ft_strdup.c \
	    ft_substr.c \
	    ft_strjoin.c \
	    ft_strtrim.c \
	    ft_split.c \
	    ft_itoa.c \
	    ft_strmapi.c \
	    ft_striteri.c \
	    ft_putchar_fd.c \
	    ft_putstr_fd.c \
	    ft_putendl_fd.c \
	    ft_putnbr_fd.c
BONUS = ft_lstnew_bonus.c \
	ft_lstadd_front_bonus.c \
	ft_lstsize_bonus.c \
	ft_lstlast_bonus.c \
	ft_lstadd_back_bonus.c \
	ft_lstdelone_bonus.c \
	ft_lstclear_bonus.c \
	ft_lstiter_bonus.c \
	ft_lstmap_bonus.c
OBJS = $(MANDATORY:%.c=%.o)
BONUS_OBJS = $(BONUS:%.c=%.o)
NAME = libft.a

all: $(NAME)
$(NAME): $(OBJS)
	ar -rc $(NAME) $(OBJS)
bonus: $(OBJS) $(BONUS_OBJS)
	ar -rc $(NAME) $(OBJS) $(BONUS_OBJS)
%.o: %.c
	$(CC) $(FLAGS) $(MEMFLAGS) -c $< -o $@ -I ./
clean:
	rm -f $(OBJS) $(BONUS_OBJS)
fclean: clean
	rm -f $(NAME)
re: fclean all
