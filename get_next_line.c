/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 07:46:54 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/24 09:11:36 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	check_new_line(char *stash)
{
	if (stash == '\0' || stash == '\n')
		return (1);
	return (0);
}

char	*get_next_line(int fd)
{
	int			buff_read;
	char		buffer;
	static char	*stash;
	char		*line;

	if (!fd)
		return (NULL);
	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	while (!check_new_line(stash))
	{
		buff_read = read(fd, buffer, 1);
		if (buff_read == -1)
			return (NULL);
			stash = ft_strjoin(stash, buffer);
		
	}
}
