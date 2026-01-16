/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 08:55:40 by abonnet           #+#    #+#             */
/*   Updated: 2024/12/17 10:53:59 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dest, const char *src, size_t n)
{
	size_t	i;
	size_t	len;

	if (!n)
		return (ft_strlen(src));
	len = ft_strlen(dest);
	if (len > n)
	{
		len = n;
	}
	i = 0;
	while (src[i] != '\0' && i + len + 1 < n)
	{
		dest[len + i] = src[i];
		i++;
	}
	if (len < n)
	{
		dest[len + i] = '\0';
	}
	return (len + ft_strlen(src));
}
