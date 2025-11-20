/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mvignes <mvignes@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 07:46:57 by mvignes           #+#    #+#             */
/*   Updated: 2025/11/20 08:43:32 by mvignes          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

void	ft_lstclear(gnt **get, void (*del)(void *))
{
	gnt	*tmp;

	while (*get)
	{
		tmp = (*get)->next;
			del((*get)->line);
		free(get);
		*get = tmp;
	}
}

void	ft_lstadd_back(gnt **get, gnt *new)
{
	gnt	*last;

	if (!get || !new)
		return ;
	if (!*get)
	{
		*get = new;
		return ;
	}
	while ((*get)->next)
		(*get) = (*get)->next;
	last = (*get);
	last->next = new;
}

gnt	*ft_lstnew(void *line)
{
	gnt	*element;

	element = malloc(sizeof(gnt));
	if (!element)
		return (0);
	element->line = line;
	element->next = 0;
	return (element);
}
size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;

	i = 0;
	if (size != 0)
	{
		while (src[i] != '\0' && i < size - 1)
		{
			dest[i] = src[i];
			i++;
		}
	}
	else
	{
		return (ft_strlen(src));
	}
	dest[i] = '\0';
	return (ft_strlen(src));
}
