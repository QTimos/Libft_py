/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hdyani <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:41:41 by hdyani            #+#    #+#             */
/*   Updated: 2025/10/17 12:24:11 by hdyani           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
//#include <bsd/string.h>
#include <time.h>
#include "libft.h"

int     ft_isalpha(int c);
int	ft_isdigit(int c);
int	ft_isalnum(int c);
int	ft_isascii(int c);
int	ft_isprint(int c);
size_t	ft_strlen(const char *str);
void	*ft_memset(void *s, int c, size_t n);
void	ft_bzero(void *s, size_t n);
void	*ft_memcpy(void *dest, const void *src, size_t n);
void	*ft_memmove(void *dest, const void *src, size_t n);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlcat(char *dst, const char *src, size_t size);
int	ft_toupper(int c);
int	ft_tolower(int c);
char	*ft_strchr(const char *s, int c);
char	*ft_strrchr(const char *s, int c);
int     ft_strncmp(const char *s1, const char *s2, size_t n);
void    *ft_memchr(const void *s, int c, size_t n);
int     ft_memcmp(const void *s1, const void *s2, size_t n);
char	*ft_strnstr(const char *big, const char *little, size_t len);
int	ft_atoi(const char *nptr);
void    *ft_calloc(size_t nmemb, size_t size);
char    *ft_strdup(const char *s);
char    *ft_substr(char const *s, unsigned int start, size_t len);
char    *ft_strjoin(char const *s1, char const *s2);
char    *ft_strtrim(char const *s1, char const *set);
char    **ft_split(char const *s, char c);
char    *ft_itoa(int n);
char    *ft_strmapi(char const *s, char (*f)(unsigned int, char));
void    ft_striteri(char *s, void (*f)(unsigned int, char*));
void    ft_putchar_fd(char c, int fd);
void    ft_putstr_fd(char *s, int fd);
void    ft_putendl_fd(char *s, int fd);
void    ft_putnbr_fd(int n, int fd);
t_list  *ft_lstnew(void *content);
void    ft_lstadd_front(t_list **lst, t_list *new);
int     ft_lstsize(t_list *lst);
void    ft_lstadd_back(t_list **lst, t_list *new);
void    ft_lstdelone(t_list *lst, void (*del)(void *));
void    ft_lstclear(t_list **lst, void (*del)(void *));
void    ft_lstiter(t_list *lst, void (*f)(void *));
t_list  *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));


static	char	rot13b(char c, char basis)
{
	return (((c-basis)+13)%26)+basis;
}

void	rot13(unsigned int i, char *c)
{
	(void)i;
	if('a' <= *c && *c <= 'z')
		*c = rot13b(*c,'a');
	else if ('A' <= *c && *c <= 'Z')
		*c = rot13b(*c,'A');
}

static	t_list	*make_node(int content)
{
	t_list	*node = malloc(sizeof(t_list));
	if (!node)
		return (NULL);
	int	*c = malloc(sizeof(int));
	if (!c)
	{
		free(node);
		return (NULL);
	}
	*c = content;
	node->content = c;
	node->next = NULL;
	return (node);
}

static	void	add_node(t_list **head, t_list *node)
{
	t_list	*current;

	if (!(*head))
	{
		*head = node;
		return ;
	}
	current = *head;
	while (current->next)
		current = current->next;
	current->next = node;

}

static	t_list	*make_list(int size)
{
	int	i;
	int	r;
	t_list	*head;
	t_list	*node;

	i = 1;
	head = NULL;
	while (i <= size)
	{
		r = rand() % 100;
		node = make_node(r);
		ft_lstadd_back(&head, node);
		//add_node(&head, node);
		i++;
	}
	return (head);
}


int	main(void)
{
//	printf("%d\n", ft_isalpha('R'));
//	printf("%d\n", ft_isalpha('\\'));


//	printf("%d\n", ft_isdigit('R'));
//	printf("%d\n", ft_isdigit('5'));


//	printf("%d\n", ft_isalnum('R'));
//	printf("%d\n", ft_isalnum('n'));
//	printf("%d\n", ft_isalnum('5'));
//	printf("%d\n", ft_isalnum('&'));


//	printf("%d\n", ft_isascii(0));
//	printf("%d\n", ft_isascii(433));


//	printf("%d\n", ft_isprint('\n'));
//	printf("%d\n", ft_isprint('d'));
//	printf("%d\n", ft_isprint('%'));
//	printf("%d\n", ft_isprint('3'));


//	printf("%d\n", ft_strlen("That's it"));


//	char str[50] = "Hello";
//	printf("%s\n", str);
//	ft_memset(str, 'd', 3);
//	printf("%s\n", str);


//	char str[50] = "Hello";
//	printf("%s\n", str);
//	ft_bzero(str, 3);
//	printf("%s\n", (str));
//	printf("%s\n", (str + 3));


//	char buffer1[100] = "Hello, world!";
//	char buffer2[100];
//	ft_memcpy(buffer2, buffer1, 13);
//	printf("ft_memcpy : %s\n", buffer2);


/*
	char str1[50] = "Hello World!";
	char str2[50] = "Hello World!";

	printf("=== Test 1: Non-overlapping ===\n");
	printf("Before: %s\n", str1);
	ft_memmove(str1 + 20, str1, 12);
	printf("After:  %s (at position 20)\n", str1 + 20);

	printf("\n=== Test 2-1: Overlapping (dest after src) ===\n");
	strcpy(str1, "Hello World!");
	printf("Before: %s\n", str1);
	ft_memmove(str1 + 3, str1, 9);
	printf("After:  %s\n", str1);

	printf("\n=== Test 2-2:RM Overlapping (dest after src) ===\n");
	strcpy(str1, "Hello World!");
	printf("Before: %s\n", str1);
	memmove(str1 + 3, str1, 9);
	printf("After:  %s\n", str1);

	printf("\n=== Test 3-1: Overlapping (dest < src) ===\n");
	strcpy(str1, "Hello World!");
	printf("Before: %s\n", str1);
	ft_memmove(str1, str1 + 6, 6);
	printf("After:  %s\n", str1);

	printf("\n=== Test 3-2: RM Overlapping (dest < src) ===\n");
	strcpy(str1, "Hello World!");
	printf("Before: %s\n", str1);
	memmove(str1, str1 + 6, 6);
	printf("After:  %s\n", str1);

	printf("\n=== Test 4: Compare with standard memmove ===\n");
	strcpy(str1, "ABCDEFGHIJ");
	strcpy(str2, "ABCDEFGHIJ");

	ft_memmove(str1 + 2, str1, 5);
	memmove(str2 + 2, str2, 5);
	printf("ft_memmove: %s\n", str1);
	printf("memmove:    %s\n", str2);
	printf("Match: %s\n", strcmp(str1, str2) == 0 ? "YES ✓" : "NO ✗");

	printf("\n=== Test 5: Edge case (n = 0) ===\n");
	strcpy(str1, "Test");
	ft_memmove(str1, str1 + 1, 0);
	printf("After n=0: %s (should be unchanged)\n", str1);
*/



/*
	char	src[100] = "Hello, World!";
	char	dest[100];
	int	bytes = ft_strlcpy(dest, src, 4);
	printf("Tried to copy %d  // What was copied to the dest: %s\n", bytes, dest);
*/


/*
	char	src[100] = "Hello, World!";
	char	dest[100] = "Why ";
	int	bytes = ft_strlcat(dest, src, 14);
	printf("Tried to copy %d  // What was concatenated to the dest: %s\n", bytes, dest);
*/


//	char	c = 'g';
//	printf("%c\n", c);
//	c = ft_toupper(c);
//	printf("%c\n", c);


//	char	c = 'G';
//	printf("%c\n", c);
//	c = ft_tolower(c);
//	printf("%c\n", c);


//	char *s = "hello";
//	char *r = ft_strchr(s, 'l');
//	if (r)
//		printf("%s\n", r);


//	char *s = "hello";
//	char *r = ft_strrchr(s, 'l');
//	if (r)
//		printf("%s\n", r);


//	printf("%d\n", ft_strncmp("abd", "abd", 2));


//	char str[] = "hello";
//	char *res = ft_memchr(str, 'l', 5);
//	if (res)
//	    printf("Found '%c' at position %ld\n", *res, res - str);
//	else
//	    printf("Character not found\n");


//	char a[] = "abc";
//	char b[] = "abd";
//	char c[] = "dkdkll";
//	char d[] = "dkdkl";
//	printf("Result: %d\n", ft_memcmp(a, b, 3));
//	printf("Result: %d\n", memcmp(a, b, 3));
//	printf("Result: %d\n", ft_memcmp(c, d, 55));
//	printf("Result: %d\n", memcmp(c, d, 55));


//	printf("ft_strnstr result 1: %s\n", ft_strnstr("hello", "ll", 5));
//	printf("strnstr result 1: %s\n", strnstr("hello", "ll", 5));
//	printf("ft_strnstr result 2: %s\n", ft_strnstr("hello", "ll", 2));
//	printf("strnstr result 2: %s\n", strnstr("hello", "ll", 2));


//	printf("ft_atoi result 1: %d\n", ft_atoi("-5466"));
//	printf("atoi result 1: %d\n", atoi("-5466"));
//	printf("ft_atoi result 2: %d\n", ft_atoi("+-5466ello"));
//	printf("atoi result 2: %d\n", atoi("+-5466ello"));


//	int *p1 = ft_calloc(0, sizeof(int));
//	if (!p1) 
//		return 0;
//	printf("%d %d %d\n", p1[0], p1[1], p1[2]);
//	free(p1);
//	int *p2 = calloc(0, sizeof(int));
//	if (!p2) 
//		return 0;
//	printf("%d %d %d\n", p2[0], p2[1], p2[2]);
//	free(p2);


//	char *c = ft_strdup("Hi y'all! How are y'all doing?");
//	if (!c) 
//		return 0;
//	printf("%s\n", c);
//	free(c);
//	char *c2 = strdup("Hi y'all! How are y'all doing?");
//	if (!c2) 
//		return 0;
//	printf("%s\n", c2);
//	free(c2);


//	char *sub = ft_substr("Hello, world!", 7, 5);
//	if (!sub) 
//		return 0;
//	printf("%s\n", sub);
//	free(sub);


//	char *s1 = "Hello";
//	char *s2 = ", world!";
//	char *joined = ft_strjoin(s1, s2);
//	if (!joined) 
//		return 0;
//	printf("%s\n", joined);
//	free(joined);


//	char *original = "!.!!k!kkkk!.!k";
//	char *set = ".!";
//	char *trimmed = ft_strtrim(original, set);
//	if (trimmed)
//	{
//	    printf("Original: \"%s\"\n", original);
//	    printf("Trimmed : \"%s\"\n", trimmed);
//	    free(trimmed);
//	}
//	else
//	    printf("Memory allocation failed.\n");
//	char *original1 = "!.!!k!kkkk!.!k!.";
//	char *set1 = ".!";
//	char *trimmed1 = ft_strtrim(original1, set1);
//	if (trimmed1)
//	{
//	    printf("Original: \"%s\"\n", original1);
//	    printf("Trimmed : \"%s\"\n", trimmed1);
//	    free(trimmed1);
//	}
//	else
//	    printf("Memory allocation failed.\n");


//	char	**split;
//	split = ft_split(" ks dkd   kf kk   lasdf      ", ' ');
//	for (int i = 0; i < 5; i++)
//		printf("%s\n", split[i]);
//	free(split);


//	char	*ascii;
//	ascii = ft_itoa(-1348798249);
//	printf("%s\n", ascii);


//	char	*str = "Uryyb, jbeyq!";
//	char	*strrot;
//	strrot = ft_strmapi(str, rot13);
//	printf("Original: %s\n", str);
//	printf("With rot13: %s\n", strrot);
//	free(strrot);


//	char	str[] = "Uryyb, jbeyq!";
//	printf("Original: %s\n", str);
//	ft_striteri(str, rot13);
//	printf("With rot13: %s\n", str);


//	int	fd = open("/home/hdyani/Libft/test.txt", O_RDWR);
//	ft_putchar_fd('d', fd);


//	int	fd = open("/home/hdyani/Libft/test.txt", O_RDWR);
//	ft_putstr_fd("Avatar", fd);


//	int	fd = open("/home/hdyani/Libft/test.txt", O_RDWR);
//	ft_putendl_fd("Avatar", fd);


//	int	fd = open("/home/hdyani/Libft/test.txt", O_RDWR);
//	ft_putnbr_fd(58493498, fd);



//////////////////////////////////////////////////////////////////
/*			BONUS PART				*/
//////////////////////////////////////////////////////////////////


//	t_list	*head;
//	head = make_list(6);
//	int	*content;
//	while (head)
//	{
//		content = (int	*)head->content;
//		printf("%d - ", *(content));
//		head = head->next;
//	}
//	printf("\n\n\n");


//	printf("%d", ft_lstsize(head));


	return (0);
}
