/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 09:02:27 by abonnet           #+#    #+#             */
/*   Updated: 2024/12/17 10:53:27 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_itoa_fillnbr(char *nbr, int n, int len)
{
	int	i;

	i = len - 1;
	nbr[len] = '\0';
	if (n < 0)
	{
		nbr[0] = '-';
		n = -n;
	}
	while (n != 0)
	{
		nbr[i] = n % 10 + '0';
		n /= 10;
		i--;
	}
}

char	*ft_itoa(int n)
{
	char	*nbr;
	int		nb;
	int		len;

	if (n == 0)
		return (ft_strdup("0"));
	if (n == -2147483648)
		return (ft_strdup("-2147483648"));
	len = 0;
	nb = n;
	if (nb < 0)
	{
		nb = -nb;
		len++;
	}
	while (nb != 0)
	{
		nb /= 10;
		len++;
	}
	nbr = (char *)malloc(sizeof(char) * (len + 1));
	if (!nbr)
		return (NULL);
	ft_itoa_fillnbr(nbr, n, len);
	return (nbr);
}
