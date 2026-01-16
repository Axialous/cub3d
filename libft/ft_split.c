/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 09:02:01 by abonnet           #+#    #+#             */
/*   Updated: 2024/12/17 10:53:52 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_split_countstrs(char const *s, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] != c)
		{
			count++;
			while (s[i] != c && s[i] != '\0')
				i++;
		}
		if (s[i] != '\0')
			i++;
	}
	return (count);
}

static int	ft_split_fillstrs(char **tab, int count, char const *s, char c)
{
	int	i;
	int	n;
	int	len;

	i = 0;
	n = 0;
	while (n < count)
	{
		len = 0;
		while (s[i] == c && i + len < (int)ft_strlen(s))
			i++;
		while (s[i + len] != c && i + len < (int)ft_strlen(s))
			len++;
		tab[n] = (char *)malloc(sizeof(char) * (len + 1));
		if (!tab[n])
		{
			return (n + 1);
		}
		ft_memcpy(tab[n], s + i, len);
		tab[n][len] = '\0';
		i += len;
		n++;
	}
	tab[n] = NULL;
	return (0);
}

char	**ft_split(char const *s, char c)
{
	char	**tab;
	int		count;
	int		rep;

	if (!s)
		return (NULL);
	count = ft_split_countstrs(s, c);
	tab = (char **)malloc(sizeof(char *) * (count + 1));
	if (!tab)
		return (NULL);
	rep = ft_split_fillstrs(tab, count, s, c);
	if (rep != 0)
	{
		count = 0;
		while (count < rep - 1)
		{
			free(tab[count]);
			count++;
		}
		free(tab);
		return (NULL);
	}
	return (tab);
}
