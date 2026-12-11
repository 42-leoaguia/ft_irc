/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Pass.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 14:15:13 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:58:18 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Pass.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Replies.hpp"
#include "Welcome.hpp"

Pass::Pass()
{
}

Pass::~Pass()
{
}

void	Pass::execute(Server &server,
					Client &client,
					const std::vector<std::string> &params)
{
	// 1. depois do welcome a senha ja foi aceita e nao se troca mais
	if (client.isRegistered())
	{
		client.reply(ERR_ALREADYREGISTERED,
			std::string(":") + ERR_ALREADYREGISTERED_TEXT);
		return ;
	}
	// 2. "PASS" sozinho, ou "PASS :" (parametro vazio). a senha do servidor
	// nunca e vazia (main.cpp), entao um parametro vazio e o mesmo que nenhum
	if (params.empty() || params[0].empty())
	{
		client.reply(ERR_NEEDMOREPARAMS,
			std::string("PASS :") + ERR_NEEDMOREPARAMS_TEXT);
		return ;
	}
	// 3. senha errada. o cliente pode mandar PASS varias vezes antes de se
	// registrar e so o ultimo vale (RFC 2812): um PASS errado desfaz o certo
	if (params[0] != server.getPassword())
	{
		client.setPassOk(false);
		client.reply(ERR_PASSWDMISMATCH,
			std::string(":") + ERR_PASSWDMISMATCH_TEXT);
		return ;
	}
	// 4. senha certa: nao ha resposta, o cliente segue com NICK e USER.
	// se os dois ja tinham chegado, o registro termina aqui
	client.setPassOk(true);
	tryWelcome(client);
}
