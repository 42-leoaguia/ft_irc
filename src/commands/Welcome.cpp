/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Welcome.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: davmendo <davmendo@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 10:42:16 by davmendo          #+#    #+#             */
/*   Updated: 2026/12/11 10:58:09 by davmendo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Welcome.hpp"
#include "Client.hpp"
#include "Replies.hpp"

#include <string>	// std::string

// o que o 004 (RPL_MYINFO) anuncia: versao, modos de usuario e modos de canal.
// os de canal sao os cinco do subject. de usuario o servidor nao tem nenhum,
// mas o campo nao pode ficar vazio: "o" e o que os clientes esperam ver
static const char	*VERSION = "1.0";
static const char	*USER_MODES = "o";
static const char	*CHANNEL_MODES = "itkol";

void	tryWelcome(Client &client)
{
	// 1. o welcome so sai uma vez
	if (client.isRegistered())
		return ;
	// 2. falta alguma das tres pecas: PASS certo, NICK ou USER
	if (!client.isPassOk() || client.getNickname().empty()
		|| client.getUsername().empty())
		return ;
	// 3. a partir daqui o dispatch deixa passar os comandos que exigem registro
	client.setRegistered();
	// 4. 001: prefix() devolve ":nick!user@host", aqui vai sem o ':'
	client.reply(RPL_WELCOME, std::string(":") + RPL_WELCOME_TEXT + " "
		+ client.prefix().substr(1));
	// 5. 002
	client.reply(RPL_YOURHOST, std::string(":") + RPL_YOURHOST_TEXT
		+ ", running version " + VERSION);
	// 6. 003: __DATE__ e __TIME__ sao a data e a hora em que este arquivo
	// foi compilado
	client.reply(RPL_CREATED, std::string(":") + RPL_CREATED_TEXT + " "
		+ __DATE__ + " " + __TIME__);
	// 7. 004: <servidor> <versao> <modos de usuario> <modos de canal>
	client.reply(RPL_MYINFO, std::string(RPL_MYINFO_TEXT) + " " + VERSION
		+ " " + USER_MODES + " " + CHANNEL_MODES);
}
