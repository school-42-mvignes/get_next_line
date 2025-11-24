/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 07:46:54 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/24 19:13:15 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	check_new_line(char *stash)
{
	int	i;

	if (!stash)
		return (0);
	i = 0;
	while (stash[i] != '\0')
	{
		if (stash[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*get_next_line(int fd)
{
	int			bytes;
	char		*buffer;
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, NULL, 0) == -1)
		return (NULL);
	bytes = 1;
	buffer = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buffer)
		return (NULL);
	while (!check_new_line(stash))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes <= 0)
			break ;
		buffer[bytes] = '\0';
		stash = ft_strjoin(stash, buffer);
	}
	line = ft_substr(stash, 0, ft_strlen(stash) + 1);
	
	stash = ft_substr(stash, ft_strlen(line), ft_strlen(stash)
			- ft_strlen(line));
	
	if (bytes == 0 && ft_strlen(line) == 0)
		return (free(buffer), NULL);

	return (line);
}
int	main(void)
{
	int		fd;
	char	*fichiertest;
	char	*gnl;

	fichiertest = "fichiertest.txt";
	fd = open(fichiertest, O_RDONLY);
	gnl = get_next_line(fd);
	while (gnl)
	{
		printf("%s", gnl);
		free(gnl);
		gnl = get_next_line(fd);
	}
}
