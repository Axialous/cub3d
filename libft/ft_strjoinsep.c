/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoinsep.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 09:00:25 by abonnet           #+#    #+#             */
/*   Updated: 2025/02/04 11:07:56 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoinsep(char const *s1, char const *s2, char separator)
{
	char	*str;
	int		len1;
	int		len2;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	str = (char *)malloc(sizeof(char) * (len1 + len2 + 2));
	if (!str)
		return (NULL);
	ft_memcpy(str, s1, len1);
	str[len1] = separator;
	ft_memcpy(str + len1 + 1, s2, len2);
	str[len1 + 1 + len2] = '\0';
	return (str);
}
