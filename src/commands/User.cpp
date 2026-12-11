/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   User.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 10:16:36 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:57:53 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "User.hpp"
#include "Client.hpp"
#include "Replies.hpp"
#include "Welcome.hpp"

User::User()
{
}

User::~User()
{
}

void	User::execute(Server &server,
					Client &client,
					const std::vector<std::string> &params)
{
	// o USER nao precisa de nada do Server
	(void)server;
	// 1. depois do welcome o username ja esta no prefixo que os outros
	// clientes conhecem e nao se troca mais
	if (client.isRegistered())
	{
		client.reply(ERR_ALREADYREGISTERED,
			std::string(":") + ERR_ALREADYREGISTERED_TEXT);
		return ;
	}
	// 2. faltam parametros. um username vazio ("USER :") tambem nao serve:
	// o prefixo ficaria "nick!@host"
	if (params.size() < 4 || params[0].empty())
	{
		client.reply(ERR_NEEDMOREPARAMS,
			std::string("USER :") + ERR_NEEDMOREPARAMS_TEXT);
		return ;
	}
	// 3. params[1] (modo) e params[2] (nao usado) sao ignorados. se o PASS e
	// o NICK ja tinham chegado, o registro termina aqui
	client.setUser(params[0], params[3]);
	tryWelcome(client);
}
