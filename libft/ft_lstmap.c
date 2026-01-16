/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abonnet <abonnet@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 15:04:39 by abonnet           #+#    #+#             */
/*   Updated: 2024/12/17 10:53:33 by abonnet          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*lst_element;
	t_list	*start_lst;

	start_lst = NULL;
	if (!f || !del)
		return (start_lst);
	while (lst != NULL)
	{
		lst_element = ft_lstnew(f(lst->content));
		if (!lst_element)
		{
			ft_lstclear(&start_lst, del);
			return (NULL);
		}
		ft_lstadd_back(&start_lst, lst_element);
		lst = lst->next;
	}
	return (start_lst);
}
