/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Nick.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 12:36:14 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:57:24 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Nick.hpp"
#include "Server.hpp"
#include "Client.hpp"
#include "Channel.hpp"
#include "Replies.hpp"
#include "Welcome.hpp"

#include <cctype>	// std::isalpha, std::isalnum
#include <map>		// std::map
#include <set>		// std::set

// a RFC 2812 limita o nick a 9 caracteres, mas os servidores de hoje aceitam
// mais e o irssi usa o login da maquina como nick. sem limite nenhum, um
// nick enorme faria toda mensagem repassada estourar os 512 bytes
static const size_t	MAX_NICK_LEN = 30;

Nick::Nick()
{
}

Nick::~Nick()
{
}

// RFC 2812 2.3.1: special = "[", "]", "\", "`", "_", "^", "{", "|", "}"
static bool	isSpecial(char c)
{
	return (std::string("[]\\`_^{|}").find(c) != std::string::npos);
}

// RFC 2812 2.3.1:
//   nickname = ( letter / special ) *( letter / digit / special / "-" )
// isalpha() e isalnum() so aceitam valores de unsigned char: um char negativo
// (byte acima de 127) seria comportamento indefinido
static bool	isValidNick(const std::string &nick)
{
	if (nick.empty() || nick.size() > MAX_NICK_LEN)
		return (false);
	// o primeiro caractere nunca e digito nem '-'
	if (!std::isalpha(static_cast<unsigned char>(nick[0])) && !isSpecial(nick[0]))
		return (false);
	for (size_t i = 1; i < nick.size(); ++i)
	{
		if (!std::isalnum(static_cast<unsigned char>(nick[i]))
			&& !isSpecial(nick[i]) && nick[i] != '-')
			return (false);
	}
	return (true);
}

// manda msg ao proprio cliente e a todos os que dividem pelo menos um canal
// com ele, uma vez a cada um. o std::set nao guarda repetidos: sem ele, quem
// esta em dois canais com o cliente receberia a mesma linha duas vezes
static void	announce(Server &server, Client &client, const std::string &msg)
{
	std::set<Client*>							targets;
	std::map<std::string, Channel>				&channels = server.getChannels();
	std::map<std::string, Channel>::iterator	chan;
	std::set<Client*>::iterator					target;

	// o proprio cliente recebe sempre, mesmo sem estar em canal nenhum: e
	// assim que o irssi fica sabendo que a troca foi aceita
	targets.insert(&client);
	for (chan = channels.begin(); chan != channels.end(); ++chan)
	{
		if (!chan->second.isMember(client))
			continue ;
		const std::vector<Client*>	&members = chan->second.getMembers();
		targets.insert(members.begin(), members.end());
	}
	for (target = targets.begin(); target != targets.end(); ++target)
		(*target)->sendMessage(msg);
}

void	Nick::execute(Server &server,
					Client &client,
					const std::vector<std::string> &params)
{
	// 1. "NICK" sozinho, ou "NICK :" (parametro vazio)
	if (params.empty() || params[0].empty())
	{
		client.reply(ERR_NONICKNAMEGIVEN,
			std::string(":") + ERR_NONICKNAMEGIVEN_TEXT);
		return ;
	}
	const std::string	&nick = params[0];

	// 2. caractere invalido, comeca com digito, ou grande demais
	if (!isValidNick(nick))
	{
		client.reply(ERR_ERRONEUSNICKNAME,
			nick + " :" + ERR_ERRONEUSNICKNAME_TEXT);
		return ;
	}
	// 3. o nick ja tem dono. a busca nao diferencia maiusculas de minusculas.
	// se o dono e o proprio cliente nao ha conflito: ele pode trocar "alice"
	// por "Alice"
	Client	*owner = server.getClient(nick);

	if (owner != NULL && owner != &client)
	{
		client.reply(ERR_NICKNAMEINUSE,
			nick + " :" + ERR_NICKNAMEINUSE_TEXT);
		return ;
	}
	// 4. e exatamente o nick que ele ja tem: nada muda, nada a avisar
	if (nick == client.getNickname())
		return ;
	// 5. antes do welcome ninguem conhece este cliente ainda: so guarda, e
	// termina o registro se o PASS e o USER ja tinham chegado
	if (!client.isRegistered())
	{
		client.setNickname(nick);
		tryWelcome(client);
		return ;
	}
	// 6. ja registrado: a troca e anunciada com o prefixo ANTIGO, por isso a
	// mensagem e montada antes do setNickname()
	const std::string	msg = client.prefix() + " NICK :" + nick;

	client.setNickname(nick);
	announce(server, client, msg);
}
