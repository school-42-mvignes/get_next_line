/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 07:46:54 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/26 18:10:55 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*check_new_line(char *stash)
{
	if (!stash)
		return (NULL);
	while (*stash != '\0')
	{
		if (*stash == '\n')
			return (stash);
		stash++;
	}
	return (NULL);
}

int	ft_erreur(int fd)
{
	if (fd < 0)
		return (0);
	if (BUFFER_SIZE <= 0)
		return (0);
	if (read(fd, NULL, 0) == -1)
		return (0);
	return (1);
}

char	*ft_stash_new(int fd, char *stash)
{
	char	*buffer;
	int		bytes;

	bytes = 1;
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	while (check_new_line(stash) == 0 && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), NULL);
		buffer[bytes] = '\0';
		stash = ft_strjoin(stash, buffer);
		if (!stash)
			return (free(stash), NULL);
	}
	free(buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*tmp;

	if (!ft_erreur(fd))
		return (NULL);
	stash = ft_stash_new(fd, stash);
	if (!stash || stash[0] == '\0')
		return (free(stash), stash = NULL, NULL);
	line = ft_substr(stash, 0, (ft_strlen_c(stash) + 1));
	if (!line || line[0] == '\0')
		return (free(line), NULL);
	tmp = ft_substr(stash, ft_strlen(line), (ft_strlen(stash)
				- ft_strlen(line)));
	free(stash);
	stash = tmp;
	if (!*line)
		return (NULL);
	return (line);
}

/* int	main(void)
{
	int		fd;
	char	*fichiertest;
	char	*gnl;

	fichiertest = "fichiertest.txt";
	fd = open(fichiertest, O_RDONLY);
	gnl = get_next_line(fd);
	printf("%d\n" , BUFFER_SIZE);
	while (gnl)
	{
		printf("%s", gnl);
		free(gnl);
		gnl = get_next_line(fd);
	}
} */
