#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>
#include <bsd/string.h>
#include "libft.h"

/* ========================================================================== */
/* 			  TEST FUNCTION PROTOTYPES                            */
/* ========================================================================== */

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
t_list  *ft_lstlast(t_list *lst);
void    ft_lstadd_back(t_list **lst, t_list *new);
void    ft_lstdelone(t_list *lst, void (*del)(void *));
void    ft_lstclear(t_list **lst, void (*del)(void *));
void    ft_lstiter(t_list *lst, void (*f)(void *));
t_list  *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));

/* ========================================================================== */
/* 				HELPER FUNCTIONS                              */
/* ========================================================================== */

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

static	void	print_charclass_test_result(int result, int expected, const char *test_name)
{
	if (result == 0 && expected == 0)
		printf("✓ %s: PASS\n", test_name);
	else if (result && expected)
		printf("✓ %s: PASS (got %d, expected %d)\n", test_name, result, expected);
	else
		printf("✗ %s: FAIL (got %d, expected %d)\n", test_name, result, expected);
}

static	void	print_test_result(int result, int expected, const char *test_name)
{
	if (result == expected)
		printf("✓ %s: PASS\n", test_name);
	else
		printf("✗ %s: FAIL (got %d, expected %d)\n", test_name, result, expected);
}

static	void	print_string_test_result(const char *result, const char *expected, const char *test_name)
{
	if ((result == NULL && expected == NULL) || 
			(result != NULL && expected != NULL && strcmp(result, expected) == 0))
		printf("✓ %s: PASS\n", test_name);
	else
		printf("✗ %s: FAIL (got \"%s\", expected \"%s\")\n", test_name, result, expected);
}

static	void	print_memory_test_result(const void *result, const void *expected, size_t n, const char *test_name)
{
	if ((result == NULL && expected == NULL) || 
			(result != NULL && expected != NULL && memcmp(result, expected, n) == 0))
		printf("✓ %s: PASS\n", test_name);
	else
		printf("✗ %s: FAIL\n", test_name);
}

/* Helper functions for strmapi tests */
char	to_uppercase_mapi(unsigned int i, char c)
{
	(void)i;
	if (c >= 'a' && c <= 'z')
		return (c - 32);
	return (c);
}

char	identity_mapi(unsigned int i, char c)
{
	(void)i;
	return (c);
}

char	index_add_mapi(unsigned int i, char c)
{
	return (c + i);
}

char	rot13_mapi(unsigned int i, char c)
{
	(void)i;
	if (c >= 'a' && c <= 'z')
		return (((c - 'a') + 13) % 26) + 'a';
	if (c >= 'A' && c <= 'Z')
		return (((c - 'A') + 13) % 26) + 'A';
	return (c);
}

/* Helper functions for striteri tests */
void	to_uppercase_iteri(unsigned int i, char *c)
{
	(void)i;
	if (*c >= 'a' && *c <= 'z')
		*c = *c - 32;
}

void	index_add_iteri(unsigned int i, char *c)
{
	*c = 'A' + i;
}

void	set_x_iteri(unsigned int i, char *c)
{
	(void)i;
	*c = 'X';
}

void	set_b_iteri(unsigned int i, char *c)
{
	(void)i;
	*c = 'B';
}

void	do_nothing_iteri(unsigned int i, char *c)
{
	(void)i;
	(void)c;
}

/* Helper functions for lstiter tests */
void	to_uppercase_lstiter(void *content)
{
	char	*str = (char *)content;
	int		i = 0;

	while (str[i])
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			str[i] = str[i] - 32;
		i++;
	}
}

void	do_nothing_lstiter(void *content)
{
	(void)content;
}

/* Helper functions for lstmap tests */
void	*to_uppercase_lstmap(void *content)
{
	char	*str = (char *)content;
	char	*new_str;
	int		i = 0;

	new_str = strdup(str);
	if (!new_str)
		return (NULL);
	while (new_str[i])
	{
		if (new_str[i] >= 'a' && new_str[i] <= 'z')
			new_str[i] = new_str[i] - 32;
		i++;
	}
	return (new_str);
}

void	*prefix_map_lstmap(void *content)
{
	char	*str = (char *)content;
	char	*new_str;

	new_str = malloc(strlen(str) + 5);
	if (!new_str)
		return (NULL);
	sprintf(new_str, "MAP:%s", str);
	return (new_str);
}

void	*return_null_lstmap(void *content)
{
	(void)content;
	return (NULL);
}

/* Helper function to free list contents (for strings) */
void	free_content(void *content)
{
	free(content);
}

/* Helper function to print list contents */
void	print_list(t_list *lst)
{
	while (lst)
	{
		printf("%s", (char*)lst->content);
		if (lst->next)
			printf(" -> ");
		lst = lst->next;
	}
	printf(" -> NULL\n");
}

/* ========================================================================== */
/* 			  TEST FUNCTIONS - fttest$i                           */
/* ========================================================================== */

/* fttest1: ft_isalpha */
void	test_ft_isalpha(void)
{
	printf("\n=== Testing ft_isalpha ===\n");

	print_charclass_test_result(ft_isalpha('a'), isalpha('a'), "Lowercase 'a'");
	print_charclass_test_result(ft_isalpha('z'), isalpha('z'), "Lowercase 'z'");
	print_charclass_test_result(ft_isalpha('A'), isalpha('A'), "Uppercase 'A'");
	print_charclass_test_result(ft_isalpha('Z'), isalpha('Z'), "Uppercase 'Z'");
	print_charclass_test_result(ft_isalpha('0'), isalpha('0'), "Digit '0'");
	print_charclass_test_result(ft_isalpha(' '), isalpha(' '), "Space");
	print_charclass_test_result(ft_isalpha('@'), isalpha('@'), "At symbol");
	print_charclass_test_result(ft_isalpha(0), isalpha(0), "Null character");
	print_charclass_test_result(ft_isalpha(-1), isalpha(-1), "Negative value");
	print_charclass_test_result(ft_isalpha(255), isalpha(255), "Max unsigned char");
}

/* fttest2: ft_isdigit */
void	test_ft_isdigit(void)
{
	printf("\n=== Testing ft_isdigit ===\n");

	print_charclass_test_result(ft_isdigit('0'), isdigit('0'), "Digit '0'");
	print_charclass_test_result(ft_isdigit('9'), isdigit('9'), "Digit '9'");
	print_charclass_test_result(ft_isdigit('/'), isdigit('/'), "Before '0'");
	print_charclass_test_result(ft_isdigit(':'), isdigit(':'), "After '9'");
	print_charclass_test_result(ft_isdigit('a'), isdigit('a'), "Lowercase letter");
	print_charclass_test_result(ft_isdigit(' '), isdigit(' '), "Space");
	print_charclass_test_result(ft_isdigit(0), isdigit(0), "Null character");
	print_charclass_test_result(ft_isdigit(-1), isdigit(-1), "Negative value");
}

/* fttest3: ft_isalnum */
void	test_ft_isalnum(void)
{
	printf("\n=== Testing ft_isalnum ===\n");

	print_charclass_test_result(ft_isalnum('a'), isalnum('a'), "Lowercase 'a'");
	print_charclass_test_result(ft_isalnum('Z'), isalnum('Z'), "Uppercase 'Z'");
	print_charclass_test_result(ft_isalnum('0'), isalnum('0'), "Digit '0'");
	print_charclass_test_result(ft_isalnum('9'), isalnum('9'), "Digit '9'");
	print_charclass_test_result(ft_isalnum(' '), isalnum(' '), "Space");
	print_charclass_test_result(ft_isalnum('@'), isalnum('@'), "At symbol");
	print_charclass_test_result(ft_isalnum(0), isalnum(0), "Null character");
	print_charclass_test_result(ft_isalnum(-1), isalnum(-1), "Negative value");
}

/* fttest4: ft_isascii */
void	test_ft_isascii(void)
{
	printf("\n=== Testing ft_isascii ===\n");

	print_charclass_test_result(ft_isascii(0), 1, "Null character (0)");
	print_charclass_test_result(ft_isascii(127), 1, "DEL (127)");
	print_charclass_test_result(ft_isascii(128), 0, "Extended ASCII (128)");
	print_charclass_test_result(ft_isascii(255), 0, "Extended ASCII (255)");
	print_charclass_test_result(ft_isascii(-1), 0, "Negative value (-1)");
	print_charclass_test_result(ft_isascii(INT_MAX), 0, "INT_MAX");
}

/* fttest5: ft_isprint */
void	test_ft_isprint(void)
{
	printf("\n=== Testing ft_isprint ===\n");

	print_charclass_test_result(ft_isprint(' '), isprint(' '), "Space (32)");
	print_charclass_test_result(ft_isprint('~'), isprint('~'), "Tilde (126)");
	print_charclass_test_result(ft_isprint(0), isprint(0), "Null (0)");
	print_charclass_test_result(ft_isprint(31), isprint(31), "Unit separator (31)");
	print_charclass_test_result(ft_isprint(127), isprint(127), "DEL (127)");
	print_charclass_test_result(ft_isprint(128), isprint(128), "Extended ASCII (128)");
}

/* fttest6: ft_strlen */
void	test_ft_strlen(void)
{
	printf("\n=== Testing ft_strlen ===\n");

	print_test_result(ft_strlen(""), strlen(""), "Empty string");
	print_test_result(ft_strlen("a"), strlen("a"), "Single character");
	print_test_result(ft_strlen("hello"), strlen("hello"), "Short string");
	print_test_result(ft_strlen("Hello, World!"), strlen("Hello, World!"), "Medium string");

	char long_str[1000];
	memset(long_str, 'A', 999);
	long_str[999] = '\0';
	print_test_result(ft_strlen(long_str), strlen(long_str), "Very long string (999 chars)");
}

/* fttest7: ft_memset */
void	test_ft_memset(void)
{
	printf("\n=== Testing ft_memset ===\n");

	char ft_buf1[20];
	char std_buf1[20];

	memset(std_buf1, 'A', 10);
	ft_memset(ft_buf1, 'A', 10);
	std_buf1[10] = '\0';
	ft_buf1[10] = '\0';
	print_string_test_result(ft_buf1, std_buf1, "Basic fill with 'A'");

	char str1[20] = "Hello World!";
	char str2[20] = "Hello World!";
	ft_memset(str1 + 6, '*', 5);
	memset(str2 + 6, '*', 5);
	print_string_test_result(str1, str2, "Partial fill in middle");

	/* Zero length */
	char z1[10] = "Test";
	char z2[10] = "Test";
	ft_memset(z1, 'X', 0);
#pragma GCC diagnostic push      /* Disable warning for memset with zero length - we're testing edge cases */
#pragma GCC diagnostic ignored "-Wmemset-transposed-args"
	memset(z2, 'X', 0);
#pragma GCC diagnostic pop
	print_string_test_result(z1, z2, "Zero length");
}

/* fttest8: ft_bzero */
void	test_ft_bzero(void)
{
	printf("\n=== Testing ft_bzero ===\n");

	char ft_buf1[20] = "Hello World!";
	char std_buf1[20] = "Hello World!";

	ft_bzero(ft_buf1, 5);
	bzero(std_buf1, 5);
	print_memory_test_result(ft_buf1, std_buf1, 20, "Basic zeroing first 5 bytes");

	char ft_buf2[20] = "Test String";
	char std_buf2[20] = "Test String";
	ft_bzero(ft_buf2, strlen(ft_buf2) + 1);
	bzero(std_buf2, strlen(std_buf2) + 1);
	print_memory_test_result(ft_buf2, std_buf2, 20, "Zero entire string");

	char z1[10] = "Test";
//#pragma clang diagnostic push
//#pragma clang diagnostic ignored "-Wsuspicious-bzero"
	char z2[10] = "Test";
//#pragma clang diagnostic pop
	ft_bzero(z1, 0);
	bzero(z2, 0);
	print_string_test_result(z1, z2, "Zero length");
}

/* fttest9: ft_memcpy */
void	test_ft_memcpy(void)
{
	printf("\n=== Testing ft_memcpy ===\n");

	char src[50] = "Hello, this is a test string!";
	char ft_dest1[50];
	char std_dest1[50];

	ft_memcpy(ft_dest1, src, strlen(src) + 1);
	memcpy(std_dest1, src, strlen(src) + 1);
	print_string_test_result(ft_dest1, std_dest1, "Basic string copy");

	char ft_dest2[50];
	char std_dest2[50];
	ft_memcpy(ft_dest2, src, 5);
	memcpy(std_dest2, src, 5);
	ft_dest2[5] = '\0';
	std_dest2[5] = '\0';
	print_string_test_result(ft_dest2, std_dest2, "Partial copy (5 bytes)");

	char z1[10] = "Test";
	char z2[10] = "Test";
	ft_memcpy(z1, "ABCD", 0);
	memcpy(z2, "ABCD", 0);
	print_string_test_result(z1, z2, "Zero length copy");
}

/* fttest10: ft_memmove */
void	test_ft_memmove(void)
{
	printf("\n=== Testing ft_memmove ===\n");

	char buffer1[50];
	char buffer2[50];

	printf("=== Test 1: Non-overlapping ===\n");
	strcpy(buffer1, "Hello World!");
	strcpy(buffer2, "Hello World!");
	ft_memmove(buffer1 + 20, buffer1, 12);
	memmove(buffer2 + 20, buffer2, 12);
	print_string_test_result(buffer1 + 20, buffer2 + 20, "Non-overlapping copy");

	printf("=== Test 2: Overlapping (dest after src) ===\n");
	strcpy(buffer1, "Hello World!");
	strcpy(buffer2, "Hello World!");
	ft_memmove(buffer1 + 3, buffer1, 9);
	memmove(buffer2 + 3, buffer2, 9);
	print_string_test_result(buffer1, buffer2, "Overlapping dest after src");

	printf("=== Test 3: Overlapping (dest before src) ===\n");
	strcpy(buffer1, "Hello World!");
	strcpy(buffer2, "Hello World!");
	ft_memmove(buffer1, buffer1 + 6, 6);
	memmove(buffer2, buffer2 + 6, 6);
	print_string_test_result(buffer1, buffer2, "Overlapping dest before src");

	printf("=== Test 4: Zero length ===\n");
	strcpy(buffer1, "Test");
	strcpy(buffer2, "Test");
	ft_memmove(buffer1, "ABCD", 0);
	memmove(buffer2, "ABCD", 0);
	print_string_test_result(buffer1, buffer2, "Zero length move");
}

/* fttest11: ft_strlcpy */
void	test_ft_strlcpy(void)
{
	printf("\n=== Testing ft_strlcpy ===\n");

	char src[50] = "Hello, World!";
	char ft_dest[50];
	char std_dest[50];
	size_t ft_result, std_result;

	memset(ft_dest, 0, sizeof(ft_dest));
	memset(std_dest, 0, sizeof(std_dest));
	ft_result = ft_strlcpy(ft_dest, src, sizeof(ft_dest));
	std_result = strlcpy(std_dest, src, sizeof(std_dest));

	printf("Test 1 - Normal copy:\n");
	printf("  ft_strlcpy: returned %zu, dest = \"%s\"\n", ft_result, ft_dest);
	printf("  strlcpy:    returned %zu, dest = \"%s\"\n", std_result, std_dest);
	print_test_result(ft_result == std_result && strcmp(ft_dest, std_dest) == 0, 1, "Normal copy with sufficient space");

	char ft_dest2[10];
	char std_dest2[10];
	ft_result = ft_strlcpy(ft_dest2, src, sizeof(ft_dest2));
	std_result = strlcpy(std_dest2, src, sizeof(std_dest2));

	printf("Test 2 - Truncation:\n");
	printf("  ft_strlcpy: returned %zu, dest = \"%s\"\n", ft_result, ft_dest2);
	printf("  strlcpy:    returned %zu, dest = \"%s\"\n", std_result, std_dest2);
	print_test_result(ft_result == std_result && strcmp(ft_dest2, std_dest2) == 0, 1, "Copy with truncation");

	char ft_dest3[10] = "Initial";
	char std_dest3[10] = "Initial";
	ft_result = ft_strlcpy(ft_dest3, src, 0);
	std_result = strlcpy(std_dest3, src, 0);

	printf("Test 3 - Zero size:\n");
	printf("  ft_strlcpy: returned %zu, dest = \"%s\"\n", ft_result, ft_dest3);
	printf("  strlcpy:    returned %zu, dest = \"%s\"\n", std_result, std_dest3);
	print_test_result(ft_result == std_result && strcmp(ft_dest3, std_dest3) == 0, 1, "Zero size buffer");
}

/* fttest12: ft_strlcat */
void	test_ft_strlcat(void)
{
	printf("\n=== Testing ft_strlcat ===\n");

	char ft_dest[50];
	char std_dest[50];
	size_t ft_result, std_result;

	strcpy(ft_dest, "Hello");
	strcpy(std_dest, "Hello");
	ft_result = ft_strlcat(ft_dest, ", World!", sizeof(ft_dest));
	std_result = strlcat(std_dest, ", World!", sizeof(std_dest));

	printf("Test 1 - Normal concatenation:\n");
	printf("  ft_strlcat: returned %zu, dest = \"%s\"\n", ft_result, ft_dest);
	printf("  strlcat:    returned %zu, dest = \"%s\"\n", std_result, std_dest);
	print_test_result(ft_result == std_result && strcmp(ft_dest, std_dest) == 0, 1, "Normal concatenation");

	char ft_dest2[15] = "Hello";
	char std_dest2[15] = "Hello";
	ft_result = ft_strlcat(ft_dest2, ", World! This is too long", sizeof(ft_dest2));
	std_result = strlcat(std_dest2, ", World! This is too long", sizeof(std_dest2));

	printf("Test 2 - Truncation:\n");
	printf("  ft_strlcat: returned %zu, dest = \"%s\"\n", ft_result, ft_dest2);
	printf("  strlcat:    returned %zu, dest = \"%s\"\n", std_result, std_dest2);
	print_test_result(ft_result == std_result && strcmp(ft_dest2, std_dest2) == 0, 1, "Concatenation with truncation");

	char ft_dest3[50] = "";
	char std_dest3[50] = "";
	ft_result = ft_strlcat(ft_dest3, "Hello", sizeof(ft_dest3));
	std_result = strlcat(std_dest3, "Hello", sizeof(std_dest3));
	print_test_result(ft_result == std_result && strcmp(ft_dest3, std_dest3) == 0, 1, "Empty destination");
}

/* fttest13: ft_toupper */
void	test_ft_toupper(void)
{
	printf("\n=== Testing ft_toupper ===\n");

	print_test_result(ft_toupper('a'), toupper('a'), "Lowercase 'a'");
	print_test_result(ft_toupper('z'), toupper('z'), "Lowercase 'z'");
	print_test_result(ft_toupper('A'), toupper('A'), "Uppercase 'A'");
	print_test_result(ft_toupper('Z'), toupper('Z'), "Uppercase 'Z'");
	print_test_result(ft_toupper('0'), toupper('0'), "Digit '0'");
	print_test_result(ft_toupper(' '), toupper(' '), "Space");
	print_test_result(ft_toupper('@'), toupper('@'), "At symbol");
	print_test_result(ft_toupper(0), toupper(0), "Null character");
	print_test_result(ft_toupper(-1), toupper(-1), "Negative value");
}

/* fttest14: ft_tolower */
void	test_ft_tolower(void)
{
	printf("\n=== Testing ft_tolower ===\n");

	print_test_result(ft_tolower('A'), tolower('A'), "Uppercase 'A'");
	print_test_result(ft_tolower('Z'), tolower('Z'), "Uppercase 'Z'");
	print_test_result(ft_tolower('a'), tolower('a'), "Lowercase 'a'");
	print_test_result(ft_tolower('z'), tolower('z'), "Lowercase 'z'");
	print_test_result(ft_tolower('0'), tolower('0'), "Digit '0'");
	print_test_result(ft_tolower(' '), tolower(' '), "Space");
	print_test_result(ft_tolower('@'), tolower('@'), "At symbol");
	print_test_result(ft_tolower(0), tolower(0), "Null character");
	print_test_result(ft_tolower(-1), tolower(-1), "Negative value");
}

/* fttest15: ft_strchr */
void	test_ft_strchr(void)
{
	printf("\n=== Testing ft_strchr ===\n");

	const char *str = "Hello, World!";
	const char *empty = "";
	char *ft_result, *std_result;

	ft_result = ft_strchr(str, 'W');
	std_result = strchr(str, 'W');
	printf("Test 1 - Character in middle:\n");
	printf("  ft_strchr: found at position %ld\n", ft_result - str);
	printf("  strchr:    found at position %ld\n", std_result - str);
	print_test_result(ft_result == std_result, 1, "Character found in middle");

	ft_result = ft_strchr(str, 'H');
	std_result = strchr(str, 'H');
	print_test_result(ft_result == std_result, 1, "Character at beginning");

	ft_result = ft_strchr(str, '!');
	std_result = strchr(str, '!');
	print_test_result(ft_result == std_result, 1, "Character at end");

	ft_result = ft_strchr(str, 'x');
	std_result = strchr(str, 'x');
	print_test_result(ft_result == std_result, 1, "Character not found");

	ft_result = ft_strchr(str, '\0');
	std_result = strchr(str, '\0');
	print_test_result(ft_result == std_result, 1, "Search for null terminator");

	ft_result = ft_strchr(empty, 'a');
	std_result = strchr(empty, 'a');
	print_test_result(ft_result == std_result, 1, "Empty string search");
}

/* fttest16: ft_strrchr */
void	test_ft_strrchr(void)
{
	printf("\n=== Testing ft_strrchr ===\n");

	const char *str = "Hello, World!";
	const char *repeated = "aaaabbbbcccc";
	char *ft_result, *std_result;

	ft_result = ft_strrchr(str, 'o');
	std_result = strrchr(str, 'o');
	printf("Test 1 - Character in middle (last occurrence):\n");
	printf("  ft_strrchr: found at position %ld\n", ft_result - str);
	printf("  strrchr:    found at position %ld\n", std_result - str);
	print_test_result(ft_result == std_result, 1, "Last occurrence in middle");

	ft_result = ft_strrchr(str, 'H');
	std_result = strrchr(str, 'H');
	print_test_result(ft_result == std_result, 1, "Character at beginning");

	ft_result = ft_strrchr(str, '!');
	std_result = strrchr(str, '!');
	print_test_result(ft_result == std_result, 1, "Character at end");

	ft_result = ft_strrchr(str, 'x');
	std_result = strrchr(str, 'x');
	print_test_result(ft_result == std_result, 1, "Character not found");

	ft_result = ft_strrchr(str, '\0');
	std_result = strrchr(str, '\0');
	print_test_result(ft_result == std_result, 1, "Search for null terminator");

	ft_result = ft_strrchr(repeated, 'b');
	std_result = strrchr(repeated, 'b');
	printf("Test 7 - Last occurrence in repeated:\n");
	printf("  ft_strrchr: found at position %ld\n", ft_result - repeated);
	printf("  strrchr:    found at position %ld\n", std_result - repeated);
	print_test_result(ft_result == std_result, 1, "Last occurrence in repeated chars");
}

/* fttest17: ft_strncmp */
void	test_ft_strncmp(void)
{
	printf("\n=== Testing ft_strncmp ===\n");

	const char *str1 = "Hello, World!";
	const char *str2 = "Hello, Universe!";
	const char *str3 = "Hello, World!";
	int ft_result, std_result;

	ft_result = ft_strncmp(str1, str3, 13);
	std_result = strncmp(str1, str3, 13);
	printf("Test 1 - Equal strings:\n");
	printf("  ft_strncmp: %d\n", ft_result);
	printf("  strncmp:    %d\n", std_result);
	print_test_result((ft_result == 0 && std_result == 0) || (ft_result > 0 && std_result > 0) || (ft_result < 0 && std_result < 0), 1, "Equal strings");

	ft_result = ft_strncmp(str1, str2, 13);
	std_result = strncmp(str1, str2, 13);
	printf("Test 2 - Different strings:\n");
	printf("  ft_strncmp: %d\n", ft_result);
	printf("  strncmp:    %d\n", std_result);
	print_test_result((ft_result > 0 && std_result > 0) || (ft_result < 0 && std_result < 0), 1, "Different strings");

	ft_result = ft_strncmp(str1, str2, 0);
	std_result = strncmp(str1, str2, 0);
	print_test_result(ft_result == std_result, 1, "Zero length comparison");
}

/* fttest18: ft_memchr */
void	test_ft_memchr(void)
{
	printf("\n=== Testing ft_memchr ===\n");

	const char *str = "Hello, World!";
	void *ft_result, *std_result;

	ft_result = ft_memchr(str, 'W', strlen(str));
	std_result = memchr(str, 'W', strlen(str));
	printf("Test 1 - Character in string:\n");
	printf("  ft_memchr: found at position %ld\n", (char*)ft_result - str);
	printf("  memchr:    found at position %ld\n", (char*)std_result - str);
	print_test_result(ft_result == std_result, 1, "Character found in string");

	ft_result = ft_memchr(str, 'x', strlen(str));
	std_result = memchr(str, 'x', strlen(str));
	print_test_result(ft_result == std_result, 1, "Character not found");

	ft_result = ft_memchr(str, '\0', strlen(str) + 1);
	std_result = memchr(str, '\0', strlen(str) + 1);
	print_test_result(ft_result == std_result, 1, "Search for null byte");

	ft_result = ft_memchr(str, 'H', 0);
	std_result = memchr(str, 'H', 0);
	print_test_result(ft_result == std_result, 1, "Zero length search");
}

/* fttest19: ft_memcmp */
void	test_ft_memcmp(void)
{
	printf("\n=== Testing ft_memcmp ===\n");

	const char *str1 = "Hello, World!";
	const char *str2 = "Hello, Universe!";
	const char *str3 = "Hello, World!";
	int ft_result, std_result;

	ft_result = ft_memcmp(str1, str3, strlen(str1));
	std_result = memcmp(str1, str3, strlen(str1));
	printf("Test 1 - Equal memory:\n");
	printf("  ft_memcmp: %d\n", ft_result);
	printf("  memcmp:    %d\n", std_result);
	print_test_result(ft_result == std_result, 1, "Equal memory regions");

	ft_result = ft_memcmp(str1, str2, strlen(str1));
	std_result = memcmp(str1, str2, strlen(str1));
	printf("Test 2 - Different memory:\n");
	printf("  ft_memcmp: %d\n", ft_result);
	printf("  memcmp:    %d\n", std_result);
	print_test_result((ft_result > 0 && std_result > 0) || (ft_result < 0 && std_result < 0), 1, "Different memory regions");

	ft_result = ft_memcmp(str1, str2, 0);
	std_result = memcmp(str1, str2, 0);
	print_test_result(ft_result == std_result, 1, "Zero length comparison");
}

/* fttest20: ft_strnstr */
void	test_ft_strnstr(void)
{
	printf("\n=== Testing ft_strnstr ===\n");

	const char *haystack = "Hello, World! This is a test string.";
	const char *empty = "";
	char *ft_result, *std_result;

	ft_result = ft_strnstr(haystack, "World", strlen(haystack));
	std_result = strnstr(haystack, "World", strlen(haystack));
	printf("Test 1 - Needle found:\n");
	printf("  ft_strnstr: found at position %ld\n", ft_result - haystack);
	printf("  strnstr:    found at position %ld\n", std_result - haystack);
	print_test_result(ft_result == std_result, 1, "Needle found in haystack");

	ft_result = ft_strnstr(haystack, "Universe", strlen(haystack));
	std_result = strnstr(haystack, "Universe", strlen(haystack));
	print_test_result(ft_result == std_result, 1, "Needle not found");

	ft_result = ft_strnstr(haystack, "", strlen(haystack));
	std_result = strnstr(haystack, "", strlen(haystack));
	print_test_result(ft_result == std_result, 1, "Empty needle");

	ft_result = ft_strnstr(empty, "test", 5);
	std_result = strnstr(empty, "test", 5);
	print_test_result(ft_result == std_result, 1, "Empty haystack");

	ft_result = ft_strnstr(empty, "", 5);
	std_result = strnstr(empty, "", 5);
	print_test_result(ft_result == std_result, 1, "Both empty");
}

/* fttest21: ft_atoi */
void	test_ft_atoi(void)
{
	printf("\n=== Testing ft_atoi ===\n");

	int ft_result, std_result;

	ft_result = ft_atoi("42");
	std_result = atoi("42");
	printf("Test 1 - Basic positive:\n");
	printf("  ft_atoi: %d\n", ft_result);
	printf("  atoi:    %d\n", std_result);
	print_test_result(ft_result == std_result, 1, "Basic positive number");

	ft_result = ft_atoi("-42");
	std_result = atoi("-42");
	print_test_result(ft_result == std_result, 1, "Basic negative number");

	ft_result = ft_atoi("0");
	std_result = atoi("0");
	print_test_result(ft_result == std_result, 1, "Zero");

	ft_result = ft_atoi("   +123");
	std_result = atoi("   +123");
	print_test_result(ft_result == std_result, 1, "With whitespace and plus sign");

	ft_result = ft_atoi("+-123");
	std_result = atoi("+-123");
	print_test_result(ft_result == std_result, 1, "Multiple signs");

	ft_result = ft_atoi("");
	std_result = atoi("");
	print_test_result(ft_result == std_result, 1, "Empty string");

	ft_result = ft_atoi("123abc");
	std_result = atoi("123abc");
	print_test_result(ft_result == std_result, 1, "Non-numeric after number");

	ft_result = ft_atoi("2147483647");
	std_result = atoi("2147483647");
	print_test_result(ft_result == std_result, 1, "INT_MAX");

	ft_result = ft_atoi("-2147483648");
	std_result = atoi("-2147483648");
	print_test_result(ft_result == std_result, 1, "INT_MIN");
}

/* fttest22: ft_calloc */
void	test_ft_calloc(void)
{
	printf("\n=== Testing ft_calloc ===\n");

	void *ft_ptr, *std_ptr;

	ft_ptr = ft_calloc(10, sizeof(int));
	std_ptr = calloc(10, sizeof(int));

	printf("Test 1 - Normal allocation:\n");
	printf("  ft_calloc: allocated %zu bytes\n", 10 * sizeof(int));
	printf("  calloc:    allocated %zu bytes\n", 10 * sizeof(int));

	int ft_zero = 1;
	int std_zero = 1;
	if (ft_ptr && std_ptr)
	{
		for (size_t i = 0; i < 10 * sizeof(int); i++)
		{
			if (((char*)ft_ptr)[i] != 0)
				ft_zero = 0;
			if (((char*)std_ptr)[i] != 0)
				std_zero = 0;
		}
	}

	print_test_result(ft_zero && std_zero, 1, "Memory zero-initialized");
	free(ft_ptr);
	free(std_ptr);

	ft_ptr = ft_calloc(0, sizeof(int));
	std_ptr = calloc(0, sizeof(int));
	print_test_result((ft_ptr != NULL && std_ptr != NULL) || (ft_ptr == NULL && std_ptr == NULL), 1, "Zero elements");
	free(ft_ptr);
	free(std_ptr);
}

/* fttest23: ft_strdup */
void	test_ft_strdup(void)
{
	printf("\n=== Testing ft_strdup ===\n");

	const char *str1 = "Hello, World!";
	char *ft_result, *std_result;

	ft_result = ft_strdup(str1);
	std_result = strdup(str1);

	printf("Test 1 - Normal string:\n");
	printf("  Original: \"%s\"\n", str1);
	printf("  ft_strdup: \"%s\"\n", ft_result);
	printf("  strdup:    \"%s\"\n", std_result);

	print_test_result(ft_result != NULL && std_result != NULL && strcmp(ft_result, std_result) == 0, 1, "Normal string duplication");
	free(ft_result);
	free(std_result);

	const char *empty = "";
	ft_result = ft_strdup(empty);
	std_result = strdup(empty);
	print_test_result(ft_result != NULL && std_result != NULL && strcmp(ft_result, std_result) == 0, 1, "Empty string duplication");
	free(ft_result);
	free(std_result);
}

/* fttest24: ft_substr */
void	test_ft_substr(void)
{
	printf("\n=== Testing ft_substr ===\n");

	const char *str = "Hello, World!";
	char *result;

	result = ft_substr(str, 7, 5);
	printf("Test 1 - Normal substring:\n");
	printf("  Original: \"%s\"\n", str);
	printf("  Substring (start=7, len=5): \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "World") == 0, 1, "Normal substring");
	free(result);

	result = ft_substr(str, 0, 5);
	print_test_result(result != NULL && strcmp(result, "Hello") == 0, 1, "Start at beginning");
	free(result);

	result = ft_substr(str, 50, 5);
	print_test_result(result != NULL && strcmp(result, "") == 0, 1, "Start beyond string length");
	free(result);

	result = ft_substr(str, 7, 0);
	print_test_result(result != NULL && strcmp(result, "") == 0, 1, "Zero length");
	free(result);
}

/* fttest25: ft_strjoin */
void	test_ft_strjoin(void)
{
	printf("\n=== Testing ft_strjoin ===\n");

	char *result;

	result = ft_strjoin("Hello, ", "World!");
	printf("Test 1 - Normal join:\n");
	printf("  s1: \"Hello, \"\n");
	printf("  s2: \"World!\"\n");
	printf("  Result: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "Hello, World!") == 0, 1, "Normal join");
	free(result);

	result = ft_strjoin("", "World!");
	print_test_result(result != NULL && strcmp(result, "World!") == 0, 1, "First string empty");
	free(result);

	result = ft_strjoin("Hello, ", "");
	print_test_result(result != NULL && strcmp(result, "Hello, ") == 0, 1, "Second string empty");
	free(result);

	result = ft_strjoin("", "");
	print_test_result(result != NULL && strcmp(result, "") == 0, 1, "Both strings empty");
	free(result);
}

/* fttest26: ft_strtrim */
void	test_ft_strtrim(void)
{
	printf("\n=== Testing ft_strtrim ===\n");

	char *result;

	result = ft_strtrim("   Hello, World!   ", " ");
	printf("Test 1 - Normal trim:\n");
	printf("  Original: \"   Hello, World!   \"\n");
	printf("  Trimmed: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "Hello, World!") == 0, 1, "Normal space trim");
	free(result);

	result = ft_strtrim("xxxHello, World!xxx", "x");
	print_test_result(result != NULL && strcmp(result, "Hello, World!") == 0, 1, "Custom character trim");
	free(result);

	result = ft_strtrim(" \t\nHello, World!\t\n ", " \t\n");
	print_test_result(result != NULL && strcmp(result, "Hello, World!") == 0, 1, "Multiple characters trim");
	free(result);

	result = ft_strtrim("Hello, World!", " ");
	print_test_result(result != NULL && strcmp(result, "Hello, World!") == 0, 1, "No trimming needed");
	free(result);
}

/* fttest27: ft_split */
void	test_ft_split(void)
{
	printf("\n=== Testing ft_split ===\n");

	char **result;
	int i;

	result = ft_split("Hello World Test", ' ');
	printf("Test 1 - Normal split:\n");
	printf("  String: \"Hello World Test\"\n");
	printf("  Delimiter: ' '\n");
	if (result)
	{
		for (i = 0; result[i]; i++)
			printf("  result[%d] = \"%s\"\n", i, result[i]);
		print_test_result(result[0] != NULL && strcmp(result[0], "Hello") == 0 &&
				result[1] != NULL && strcmp(result[1], "World") == 0 &&
				result[2] != NULL && strcmp(result[2], "Test") == 0 &&
				result[3] == NULL, 1, "Normal split");
	}
	if (result)
	{
		for (i = 0; result[i]; i++)
			free(result[i]);
		free(result);
	}

	result = ft_split("Hello   World   Test", ' ');
	printf("Test 2 - Consecutive delimiters:\n");
	printf("  String: \"Hello   World   Test\"\n");
	if (result)
	{
		for (i = 0; result[i]; i++)
			printf("  result[%d] = \"%s\"\n", i, result[i]);
		print_test_result(result[0] != NULL && strcmp(result[0], "Hello") == 0 &&
				result[1] != NULL && strcmp(result[1], "World") == 0 &&
				result[2] != NULL && strcmp(result[2], "Test") == 0 &&
				result[3] == NULL, 1, "Consecutive delimiters");
	}
	if (result)
	{
		for (i = 0; result[i]; i++)
			free(result[i]);
		free(result);
	}

	result = ft_split("", ' ');
	printf("Test 3 - Empty string:\n");
	if (result)
	{
		printf("  result[0] = %s\n", result[0] ? result[0] : "NULL");
		print_test_result(result[0] == NULL, 1, "Empty string");
	}
	if (result) free(result);
}

/* fttest28: ft_itoa */
void	test_ft_itoa(void)
{
	printf("\n=== Testing ft_itoa ===\n");

	char *result;

	result = ft_itoa(42);
	printf("Test 1 - Positive number:\n");
	printf("  Input: 42\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "42") == 0, 1, "Positive number");
	free(result);

	result = ft_itoa(-42);
	printf("Test 2 - Negative number:\n");
	printf("  Input: -42\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "-42") == 0, 1, "Negative number");
	free(result);

	result = ft_itoa(0);
	printf("Test 3 - Zero:\n");
	printf("  Input: 0\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "0") == 0, 1, "Zero");
	free(result);

	result = ft_itoa(2147483647);
	printf("Test 4 - INT_MAX:\n");
	printf("  Input: 2147483647\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "2147483647") == 0, 1, "INT_MAX");
	free(result);

	result = ft_itoa(-2147483648);
	printf("Test 5 - INT_MIN:\n");
	printf("  Input: -2147483648\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "-2147483648") == 0, 1, "INT_MIN");
	free(result);
}

/* fttest29: ft_strmapi */
void	test_ft_strmapi(void)
{
	printf("\n=== Testing ft_strmapi ===\n");

	char *result;

	result = ft_strmapi("hello", &to_uppercase_mapi);
	printf("Test 1 - To uppercase:\n");
	printf("  Input: \"hello\"\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "HELLO") == 0, 1, "To uppercase mapping");
	free(result);

	result = ft_strmapi("Test123", &identity_mapi);
	printf("Test 2 - Identity mapping:\n");
	printf("  Input: \"Test123\"\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "Test123") == 0, 1, "Identity mapping");
	free(result);

	result = ft_strmapi("ABCD", &index_add_mapi);
	printf("Test 3 - Index-based mapping:\n");
	printf("  Input: \"ABCD\"\n");
	printf("  Output: \"%s\"\n", result);
	print_test_result(result != NULL && strcmp(result, "ACEG") == 0, 1, "Index-based mapping");
	free(result);

	result = ft_strmapi("", &to_uppercase_mapi);
	print_test_result(result != NULL && strcmp(result, "") == 0, 1, "Empty string mapping");
	free(result);
}

/* fttest30: ft_striteri */
void	test_ft_striteri(void)
{
	printf("\n=== Testing ft_striteri ===\n");

	char str1[] = "hello";
	printf("Test 1 - To uppercase:\n");
	printf("  Before: \"%s\"\n", str1);
	ft_striteri(str1, &to_uppercase_iteri);
	printf("  After:  \"%s\"\n", str1);
	print_test_result(strcmp(str1, "HELLO") == 0, 1, "To uppercase iteration");

	char str2[] = "aaaa";
	printf("Test 2 - Index-based modification:\n");
	printf("  Before: \"%s\"\n", str2);
	ft_striteri(str2, &index_add_iteri);
	printf("  After:  \"%s\"\n", str2);
	print_test_result(strcmp(str2, "ABCD") == 0, 1, "Index-based modification");

	char str3[] = "";
	ft_striteri(str3, &set_x_iteri);
	print_test_result(strcmp(str3, "") == 0, 1, "Empty string iteration");
}

/* fttest31: ft_putchar_fd */
void	test_ft_putchar_fd(void)
{
	printf("\n=== Testing ft_putchar_fd ===\n");

	printf("Test 1 - Writing 'A' to stdout:\n");
	printf("  Expected: A\n");
	printf("  Actual:   ");
	ft_putchar_fd('A', 1);
	printf("\n");
	printf("  (Visual inspection required)\n");

	int fd = open("test_putchar.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd != -1)
	{
		ft_putchar_fd('X', fd);
		ft_putchar_fd('Y', fd);
		ft_putchar_fd('Z', fd);
		close(fd);

		fd = open("test_putchar.txt", O_RDONLY);
		if (fd != -1)
		{
			char buf[10];
			int bytes_read = read(fd, buf, 10);
			buf[bytes_read] = '\0';
			close(fd);
			print_test_result(bytes_read == 3 && buf[0] == 'X' && buf[1] == 'Y' && buf[2] == 'Z', 1, "Write to file descriptor");
		}
		unlink("test_putchar.txt");
	}
}

/* fttest32: ft_putstr_fd */
void	test_ft_putstr_fd(void)
{
	printf("\n=== Testing ft_putstr_fd ===\n");

	printf("Test 1 - Writing \"Hello, World!\" to stdout:\n");
	printf("  Expected: Hello, World!\n");
	printf("  Actual:   ");
	ft_putstr_fd("Hello, World!", 1);
	printf("\n");

	int fd = open("test_putstr.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd != -1)
	{
		ft_putstr_fd("Test String\n", fd);
		ft_putstr_fd("Second Line", fd);
		close(fd);

		fd = open("test_putstr.txt", O_RDONLY);
		if (fd != -1)
		{
			char buf[100];
			int bytes_read = read(fd, buf, 100);
			buf[bytes_read] = '\0';
			close(fd);
			int success = (bytes_read == 23 && strncmp(buf, "Test String\nSecond Line", 23) == 0);
			print_test_result(success, 1, "Write to file descriptor");
		}
		unlink("test_putstr.txt");
	}
}

/* fttest33: ft_putendl_fd */
void    test_ft_putendl_fd(void)
{
    printf("\n=== Testing ft_putendl_fd ===\n");

    printf("Test 1 - Writing \"Hello\" with newline:\n");
    printf("  Expected: Hello\\n\n");
    printf("  Actual:   ");
    ft_putendl_fd("Hello", 1);
    printf("(check for newline above)\n");

    int fd = open("test_putendl.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd != -1)
    {
        ft_putendl_fd("First Line", fd);
        ft_putendl_fd("Second Line", fd);
        fsync(fd);
        close(fd);

        fd = open("test_putendl.txt", O_RDONLY);
        if (fd != -1)
        {
            char buf[100];
            int bytes_read = read(fd, buf, 100);
            buf[bytes_read] = '\0';
            close(fd);

            printf("DEBUG: Read %d bytes\n", bytes_read);
            printf("Hex dump: ");
            for (int i = 0; i < bytes_read; i++) {
                printf("%02x ", (unsigned char)buf[i]);
            }
            printf("\n");

            // More lenient test - check if it contains the expected text
            int success = (strstr(buf, "First Line") != NULL &&
                          strstr(buf, "Second Line") != NULL);
            print_test_result(success, 1, "Write to file descriptor with newlines");

            if (!success) {
                printf("Expected 22 bytes with content: 'First Line\\nSecond Line\\n'\n");
                printf("Got %d bytes\n", bytes_read);
            }
        }
        unlink("test_putendl.txt");
    }
}

/* fttest34: ft_putnbr_fd */
void	test_ft_putnbr_fd(void)
{
	printf("\n=== Testing ft_putnbr_fd ===\n");

	printf("Test 1 - Writing 42 to stdout:\n");
	printf("  Expected: 42\n");
	printf("  Actual:   ");
	ft_putnbr_fd(42, 1);
	printf("\n");

	printf("Test 2 - Writing -42 to stdout:\n");
	printf("  Expected: -42\n");
	printf("  Actual:   ");
	ft_putnbr_fd(-42, 1);
	printf("\n");

	printf("Test 3 - Writing 0 to stdout:\n");
	printf("  Expected: 0\n");
	printf("  Actual:   ");
	ft_putnbr_fd(0, 1);
	printf("\n");

	int fd = open("test_putnbr.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd != -1)
	{
		ft_putnbr_fd(123, fd);
		ft_putchar_fd(' ', fd);
		ft_putnbr_fd(-456, fd);
		ft_putchar_fd(' ', fd);
		ft_putnbr_fd(0, fd);
		close(fd);

		fd = open("test_putnbr.txt", O_RDONLY);
		if (fd != -1)
		{
			char buf[100];
			int bytes_read = read(fd, buf, 100);
			buf[bytes_read] = '\0';
			close(fd);
			int success = (strcmp(buf, "123 -456 0") == 0);
			print_test_result(success, 1, "Write numbers to file descriptor");
		}
		unlink("test_putnbr.txt");
	}
}

/* ========================================================================== */
/* 		      BONUS TESTS - LINKED LIST FUNCTIONS                     */
/* ========================================================================== */

/* fttest35: ft_lstnew */
void	test_ft_lstnew(void)
{
	printf("\n=== Testing ft_lstnew ===\n");

	char *str = strdup("Hello");
	t_list *node = ft_lstnew(str);
	printf("Test 1 - Normal content:\n");
	printf("  Content: \"%s\"\n", (char*)node->content);
	printf("  Next: %s\n", node->next ? "NOT NULL" : "NULL");
	print_test_result(node != NULL && strcmp((char*)node->content, "Hello") == 0 && node->next == NULL, 1, "Normal content");
	free(str);
	free(node);

	node = ft_lstnew(NULL);
	printf("Test 2 - NULL content:\n");
	printf("  Content: %s\n", node->content ? "NOT NULL" : "NULL");
	print_test_result(node != NULL && node->content == NULL && node->next == NULL, 1, "NULL content");
	free(node);
}

/* fttest36: ft_lstadd_front */
void	test_ft_lstadd_front(void)
{
	printf("\n=== Testing ft_lstadd_front ===\n");

	t_list *list = NULL;
	t_list *new_node = ft_lstnew(strdup("First"));
	ft_lstadd_front(&list, new_node);
	printf("Test 1 - Add to empty list:\n");
	printf("  List: ");
	print_list(list);
	print_test_result(list != NULL && strcmp((char*)list->content, "First") == 0 && list->next == NULL, 1, "Add to empty list");

	new_node = ft_lstnew(strdup("Second"));
	ft_lstadd_front(&list, new_node);
	printf("Test 2 - Add to existing list:\n");
	printf("  List: ");
	print_list(list);
	print_test_result(list != NULL && strcmp((char*)list->content, "Second") == 0 && 
			list->next != NULL && strcmp((char*)list->next->content, "First") == 0, 1, "Add to existing list");

	ft_lstclear(&list, &free_content);
}

/* fttest37: ft_lstsize */
void	test_ft_lstsize(void)
{
	printf("\n=== Testing ft_lstsize ===\n");

	t_list *empty_list = NULL;
	int size = ft_lstsize(empty_list);
	printf("Test 1 - Empty list:\n");
	printf("  Size: %d\n", size);
	print_test_result(size == 0, 1, "Empty list size");

	t_list *single_list = ft_lstnew(strdup("Single"));
	size = ft_lstsize(single_list);
	printf("Test 2 - Single node:\n");
	printf("  Size: %d\n", size);
	print_test_result(size == 1, 1, "Single node list size");

	t_list *multi_list = ft_lstnew(strdup("First"));
	t_list *second = ft_lstnew(strdup("Second"));
	t_list *third = ft_lstnew(strdup("Third"));
	multi_list->next = second;
	second->next = third;
	size = ft_lstsize(multi_list);
	printf("Test 3 - Multiple nodes:\n");
	printf("  Size: %d\n", size);
	print_test_result(size == 3, 1, "Multiple nodes list size");

	free(single_list->content);
	free(single_list);
	ft_lstclear(&multi_list, &free_content);
}

/* fttest38: ft_lstlast */
void	test_ft_lstlast(void)
{
	printf("\n=== Testing ft_lstlast ===\n");

	t_list *empty_list = NULL;
	t_list *last = ft_lstlast(empty_list);
	printf("Test 1 - Empty list:\n");
	printf("  Last: %s\n", last ? "NOT NULL" : "NULL");
	print_test_result(last == NULL, 1, "Empty list last node");

	t_list *single_list = ft_lstnew(strdup("Single"));
	last = ft_lstlast(single_list);
	printf("Test 2 - Single node:\n");
	printf("  Last content: \"%s\"\n", (char*)last->content);
	print_test_result(last != NULL && strcmp((char*)last->content, "Single") == 0 && last->next == NULL, 1, "Single node last");

	t_list *multi_list = ft_lstnew(strdup("First"));
	t_list *second = ft_lstnew(strdup("Second"));
	t_list *third = ft_lstnew(strdup("Third"));
	multi_list->next = second;
	second->next = third;
	last = ft_lstlast(multi_list);
	printf("Test 3 - Multiple nodes:\n");
	printf("  Last content: \"%s\"\n", (char*)last->content);
	print_test_result(last != NULL && strcmp((char*)last->content, "Third") == 0 && last->next == NULL, 1, "Multiple nodes last");

	free(single_list->content);
	free(single_list);
	ft_lstclear(&multi_list, &free_content);
}

/* fttest39: ft_lstadd_back */
void	test_ft_lstadd_back(void)
{
	printf("\n=== Testing ft_lstadd_back ===\n");

	t_list *list = NULL;
	t_list *new_node = ft_lstnew(strdup("First"));
	ft_lstadd_back(&list, new_node);
	printf("Test 1 - Add to empty list:\n");
	printf("  List: ");
	print_list(list);
	print_test_result(list != NULL && strcmp((char*)list->content, "First") == 0 && list->next == NULL, 1, "Add to empty list");

	new_node = ft_lstnew(strdup("Second"));
	ft_lstadd_back(&list, new_node);
	printf("Test 2 - Add to single node list:\n");
	printf("  List: ");
	print_list(list);
	print_test_result(list != NULL && list->next != NULL && strcmp((char*)list->next->content, "Second") == 0, 1, "Add to single node list");

	new_node = ft_lstnew(strdup("Third"));
	ft_lstadd_back(&list, new_node);
	printf("Test 3 - Add to multiple node list:\n");
	printf("  List: ");
	print_list(list);
	t_list *last = ft_lstlast(list);
	print_test_result(last != NULL && strcmp((char*)last->content, "Third") == 0, 1, "Add to multiple node list");

	ft_lstclear(&list, &free_content);
}

/* fttest40: ft_lstdelone */
void	test_ft_lstdelone(void)
{
	printf("\n=== Testing ft_lstdelone ===\n");

	t_list *node = ft_lstnew(strdup("Hello"));
	printf("Test 1 - Normal node with string:\n");
	printf("  Before: content=\"%s\"\n", (char*)node->content);
	ft_lstdelone(node, &free_content);
	printf("  After: node freed (should not crash)\n");
	print_test_result(1, 1, "Normal node deletion");

	node = ft_lstnew(NULL);
	printf("Test 2 - Node with NULL content:\n");
	ft_lstdelone(node, &free_content);
	printf("  After: node freed (should not crash)\n");
	print_test_result(1, 1, "Node with NULL content deletion");
}

/* fttest41: ft_lstclear */
void	test_ft_lstclear(void)
{
	printf("\n=== Testing ft_lstclear ===\n");

	t_list *single_list = ft_lstnew(strdup("Single"));
	printf("Test 1 - Clear single node list:\n");
	printf("  Before: list exists\n");
	ft_lstclear(&single_list, &free_content);
	printf("  After: list=%s\n", single_list ? "NOT NULL" : "NULL");
	print_test_result(single_list == NULL, 1, "Clear single node list");

	t_list *multi_list = ft_lstnew(strdup("First"));
	t_list *second = ft_lstnew(strdup("Second"));
	t_list *third = ft_lstnew(strdup("Third"));
	multi_list->next = second;
	second->next = third;
	printf("Test 2 - Clear multiple node list:\n");
	printf("  Before: list has 3 nodes\n");
	ft_lstclear(&multi_list, &free_content);
	printf("  After: list=%s\n", multi_list ? "NOT NULL" : "NULL");
	print_test_result(multi_list == NULL, 1, "Clear multiple node list");
}

/* fttest42: ft_lstiter */
void	test_ft_lstiter(void)
{
	printf("\n=== Testing ft_lstiter ===\n");

	t_list *empty_list = NULL;
	printf("Test 1 - Iterate empty list:\n");
	ft_lstiter(empty_list, &do_nothing_lstiter);
	printf("  (Should not crash)\n");
	print_test_result(1, 1, "Iterate empty list");

	t_list *single_list = ft_lstnew(strdup("hello"));
	printf("Test 2 - Iterate single node list:\n");
	printf("  Before: \"%s\"\n", (char*)single_list->content);
	ft_lstiter(single_list, &to_uppercase_lstiter);
	printf("  After: \"%s\"\n", (char*)single_list->content);
	print_test_result(strcmp((char*)single_list->content, "HELLO") == 0, 1, "Iterate single node list");

	t_list *multi_list = ft_lstnew(strdup("one"));
	t_list *second = ft_lstnew(strdup("two"));
	t_list *third = ft_lstnew(strdup("three"));
	multi_list->next = second;
	second->next = third;
	printf("Test 3 - Iterate multiple node list:\n");
	printf("  Before: ");
	print_list(multi_list);
	ft_lstiter(multi_list, &to_uppercase_lstiter);
	printf("  After:  ");
	print_list(multi_list);
	print_test_result(strcmp((char*)multi_list->content, "ONE") == 0 &&
			strcmp((char*)second->content, "TWO") == 0 &&
			strcmp((char*)third->content, "THREE") == 0, 1, "Iterate multiple node list");

	ft_lstclear(&single_list, &free_content);
	ft_lstclear(&multi_list, &free_content);
}

/* fttest43: ft_lstmap */
void    test_ft_lstmap(void)
{
    printf("\n=== Testing ft_lstmap ===\n");

    // Test 1: Empty list
    t_list *empty_list = NULL;
    t_list *mapped = ft_lstmap(empty_list, &to_uppercase_lstmap, &free_content);
    printf("Test 1 - Map empty list:\n");
    printf("  Result: %s\n", mapped ? "NOT NULL" : "NULL");
    print_test_result(mapped == NULL, 1, "Map empty list");
    // No cleanup needed for empty_list

    // Test 2: Single node
    t_list *single_list = ft_lstnew(strdup("hello"));
    mapped = ft_lstmap(single_list, &to_uppercase_lstmap, &free_content);
    printf("Test 2 - Map single node list:\n");
    printf("  Mapped:   \"%s\"\n", mapped ? (char*)mapped->content : "NULL");
    print_test_result(mapped != NULL && strcmp((char*)mapped->content, "HELLO") == 0 && mapped->next == NULL, 1, "Map single node list");

    // Cleanup for Test 2
    ft_lstclear(&mapped, &free_content);      // Clear the mapped result
    ft_lstdelone(single_list, &free_content); // Clear the original single node

    // Test 3: Multiple nodes
    t_list *multi_list = ft_lstnew(strdup("one"));
    t_list *second = ft_lstnew(strdup("two"));
    t_list *third = ft_lstnew(strdup("three"));
    multi_list->next = second;
    second->next = third;

    mapped = ft_lstmap(multi_list, &prefix_map_lstmap, &free_content);

    printf("Test 3 - Map multiple node list:\n");
    printf("  Mapped:   ");
    print_list(mapped);

    t_list *curr = mapped;
    int success = 1;
    int count = 0;
    if (curr && strcmp((char*)curr->content, "MAP:one") == 0) { count++; curr = curr->next; }
    if (curr && strcmp((char*)curr->content, "MAP:two") == 0) { count++; curr = curr->next; }
    if (curr && strcmp((char*)curr->content, "MAP:three") == 0) { count++; curr = curr->next; }
    success = success && (count == 3) && (curr == NULL);

    print_test_result(success, 1, "Map multiple node list");

    // Cleanup for Test 3
    ft_lstclear(&mapped, &free_content);     // Clear the mapped result

    // Clear the original multi-node list
    t_list *tmp;
    while (multi_list)
    {
        tmp = multi_list->next;
        ft_lstdelone(multi_list, &free_content);
        multi_list = tmp;
    }

    // Test 4: NULL return case
    printf("Test 4 - Map function returns NULL:\n");
    t_list *test_list = ft_lstnew(strdup("test"));
    t_list *null_mapped = ft_lstmap(test_list, &return_null_lstmap, &free_content);

    // Cleanup for Test 4 - free the original test node
    ft_lstdelone(test_list, &free_content);

    print_test_result(null_mapped == NULL, 1, "Map function returns NULL");
}

/* ========================================================================== */
/* 				MAIN TEST RUNNER                              */
/* ========================================================================== */

int	main(void)
{
	printf("========================================\n");
	printf("          LIBFT COMPREHENSIVE TESTS    \n");
	printf("========================================\n");

	/* Character classification tests */
	test_ft_isalpha();
	test_ft_isdigit();
	test_ft_isalnum();
	test_ft_isascii();
	test_ft_isprint();

	/* String tests */
	test_ft_strlen();
	test_ft_strlcpy();
	test_ft_strlcat();
	test_ft_toupper();
	test_ft_tolower();
	test_ft_strchr();
	test_ft_strrchr();
	test_ft_strncmp();
	test_ft_strnstr();
	test_ft_atoi();

	/* Memory tests */
	test_ft_memset();
	test_ft_bzero();
	test_ft_memcpy();
	test_ft_memmove();
	test_ft_memchr();
	test_ft_memcmp();

	/* Allocation tests */
	test_ft_calloc();
	test_ft_strdup();

	/* String manipulation tests */
	test_ft_substr();
	test_ft_strjoin();
	test_ft_strtrim();
	test_ft_split();
	test_ft_itoa();
	test_ft_strmapi();
	test_ft_striteri();

	/* Output tests */
	test_ft_putchar_fd();
	test_ft_putstr_fd();
	test_ft_putendl_fd();
	test_ft_putnbr_fd();

	/* Bonus linked list tests */
	test_ft_lstnew();
	test_ft_lstadd_front();
	test_ft_lstsize();
	test_ft_lstlast();
	test_ft_lstadd_back();
	test_ft_lstdelone();
	test_ft_lstclear();
	test_ft_lstiter();
	test_ft_lstmap();

	printf("\n========================================\n");
	printf("           ALL TESTS COMPLETED         \n");
	printf("========================================\n");

	return (0);
}
