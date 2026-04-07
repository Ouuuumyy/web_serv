#include "parser.hpp"

Config Parser::parse()
{
    while(i < tokens.size())
    {
        if(tokens[i].value == "server")
        {
            i++;
            if(i >= tokens.size() || tokens[i].value != "{")
                throw std::runtime_error("Error: expected { after server keyword in line: " + tokens[i].line);
            i++;
            parseServer();
        }
        else
            throw std::runtime_error("Error: undefined directive outside server block");
    }
    return _config;
}

void Parser::parseServer()
{
    ServerBlock server;
    while(i < tokens.size() && tokens[i].type != CLOSE_BRACE)
    {
        Token &token = tokens[i];
        if(token.value == "listen")
        {
            i++;
            parseListenDirective(server);// i will implement this next
            expectSemicolon();
        }
        else if(token.value == "server_names")
        {
            i++;
            server.server_names.push_back(tokens[i].value);
            i++;
            expectSemicolon();
        }
        else if(token.value == "client_max_body_size")
        {
            i++;
            server.client_max_body_size = parseSize(tokens[i].value);
            i++;
            expectSemicolon();
        }
        else if(token.value == "error_pages")
        {
            
        }
        else if(token.value == "location")
        {
            parseLocation(server);//this too 
        }
        else if(token.value == "root")
        {
            i++;
            server.root = tokens[i].value;
            expectSemicolon();
        }
       
      

    }
}

void Parser::expectSemicolon()
{
    if(tokens[i].type != SEMICOLON)
        throw std::runtime_error("expected semicolon at line " + tokens[i].line);
    i++;
}