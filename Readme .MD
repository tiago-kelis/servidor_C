# 🚀 Servidor Backend Robusto em C

Um servidor HTTP backend completo e robusto escrito em C puro, com suporte a multi-threading, logging colorido, e tratamento de erros robusto.

## ✨ Características

- ✅ **Multi-threading**: Cada conexão é tratada em uma thread separada
- ✅ **Logging Avançado**: Sistema de logs com cores e timestamps
- ✅ **HTTP Parser**: Parse completo de requisições HTTP
- ✅ **Rotas RESTful**: Suporte a múltiplos endpoints GET e POST
- ✅ **Estatísticas**: Monitoramento de requisições e conexões
- ✅ **Shutdown Gracioso**: Tratamento de sinais SIGINT/SIGTERM
- ✅ **Tratamento de Erros**: Tratamento robusto de erros em todas as operações
- ✅ **Thread-Safe**: Uso de mutexes para operações concorrentes

## 📋 Requisitos

- GCC (GNU Compiler Collection)
- Make
- Sistema operacional Linux/Unix
- Bibliotecas padrão do C (pthread, socket)

## 🔧 Instalação

### Ubuntu/Debian

```bash
# Instalar dependências
sudo apt-get update
sudo apt-get install build-essential gcc make

# Ou usar o comando do Makefile
make install-deps
```

### Compilação

```bash
# Compilar o servidor
make

# Ou recompilar do zero
make rebuild
```

## 🚀 Como Usar

### Iniciar o servidor

```bash
# Porta padrão (8080)
./server

# Porta personalizada
./server 3000

# Ou usar o Makefile
make run

# Executar em porta específica
make run-port PORT=3000
```

### Parar o servidor

Pressione `Ctrl+C` para encerrar graciosamente o servidor.

## 📡 Endpoints da API

### 1. Página Inicial
```http
GET /
```
Retorna uma página HTML com informações sobre o servidor e endpoints disponíveis.

**Resposta**: HTML com interface amigável

---

### 2. Status do Servidor
```http
GET /api/status
```
Retorna o status atual do servidor.

**Resposta**:
```json
{
  "status": "online",
  "version": "1.0.0",
  "message": "Servidor funcionando corretamente"
}
```

---

### 3. Estatísticas
```http
GET /api/stats
```
Retorna estatísticas de uso do servidor.

**Resposta**:
```json
{
  "total_requests": 42,
  "active_connections": 3,
  "uptime_seconds": 3600,
  "server_version": "1.0.0"
}
```

---

### 4. Saudação Personalizada
```http
GET /api/hello?name=João
```
Retorna uma saudação personalizada.

**Parâmetros**:
- `name` (opcional): Nome para saudação

**Resposta**:
```json
{
  "message": "Olá, João!",
  "timestamp": 1640000000
}
```

---

### 5. Echo
```http
POST /api/echo
Content-Type: application/json

{"message": "Hello World"}
```
Retorna o corpo da requisição como resposta.

**Resposta**:
```json
{
  "echo": {"message": "Hello World"},
  "received_at": 1640000000
}
```

## 🧪 Testando o Servidor

### Usando curl

```bash
# Teste 1: Página inicial
curl http://localhost:8080/

# Teste 2: Status
curl http://localhost:8080/api/status

# Teste 3: Estatísticas
curl http://localhost:8080/api/stats

# Teste 4: Saudação
curl http://localhost:8080/api/hello?name=Maria

# Teste 5: Echo (POST)
curl -X POST http://localhost:8080/api/echo \
  -H "Content-Type: application/json" \
  -d '{"message":"Hello World"}'

# Ou usar o comando de teste do Makefile
make test
```

### Usando navegador

Abra seu navegador e acesse:
- `http://localhost:8080/`
- `http://localhost:8080/api/status`
- `http://localhost:8080/api/stats`
- `http://localhost:8080/api/hello?name=SeuNome`

## 📁 Estrutura do Projeto

```
.
├── server.c          # Arquivo principal do servidor
├── server.h          # Cabeçalhos e estruturas
├── logger.c          # Sistema de logging
├── http_handler.c    # Tratamento de requisições HTTP
├── Makefile          # Script de compilação
└── README.md         # Documentação
```

## 🔍 Arquitetura

### Componentes Principais

1. **server.c**: 
   - Criação e gerenciamento do socket
   - Loop principal de aceitação de conexões
   - Gerenciamento de threads
   - Tratamento de sinais

2. **http_handler.c**:
   - Parse de requisições HTTP
   - Roteamento de endpoints
   - Construção de respostas HTTP
   - Handlers GET e POST

3. **logger.c**:
   - Sistema de logging colorido
   - Timestamps automáticos
   - Thread-safe

### Fluxo de Operação

```
1. Servidor inicia e cria socket TCP
2. Entra em loop esperando conexões
3. Cliente conecta → aceita conexão
4. Cria nova thread para tratar cliente
5. Thread:
   - Recebe dados
   - Parse HTTP
   - Roteia requisição
   - Envia resposta
   - Fecha conexão
6. Thread termina
7. Volta ao passo 2
```

## ⚙️ Configuração

As constantes podem ser ajustadas em `server.h`:

```c
#define DEFAULT_PORT 8080          // Porta padrão
#define MAX_CONNECTIONS 100        // Máximo de conexões na fila
#define BUFFER_SIZE 4096           // Tamanho do buffer de recepção
#define MAX_REQUEST_SIZE 8192      // Tamanho máximo da requisição
```

## 🐛 Debug e Logs

O servidor produz logs coloridos com as seguintes categorias:

- 🔵 **INFO**: Informações gerais
- 🟡 **WARNING**: Avisos
- 🔴 **ERROR**: Erros
- 🟢 **SUCCESS**: Operações bem-sucedidas

Exemplo de saída:
```
[2024-01-20 15:30:45] [INFO] Iniciando servidor na porta 8080...
[2024-01-20 15:30:45] [SUCCESS] Servidor iniciado com sucesso!
[2024-01-20 15:30:50] [INFO] Nova conexão de 127.0.0.1:54321
[2024-01-20 15:30:50] [INFO] GET / de 127.0.0.1:54321
[2024-01-20 15:30:50] [SUCCESS] Resposta 200 enviada para 127.0.0.1:54321
```

## 🔒 Segurança

### Medidas Implementadas

- ✅ Buffer overflow protection
- ✅ Validação de entrada
- ✅ Tratamento de sinais
- ✅ Limites de tamanho de requisição
- ✅ Timeout implícito do SO

### Recomendações para Produção

- [ ] Adicionar autenticação
- [ ] Implementar rate limiting
- [ ] Adicionar HTTPS/TLS
- [ ] Validação mais rigorosa de input
- [ ] Logging em arquivo
- [ ] Sistema de whitelist de IPs

## 📊 Performance

### Capacidades

- Suporta múltiplas conexões simultâneas
- Thread por conexão (modelo de concorrência)
- Baixo overhead de memória
- Respostas rápidas (< 1ms para endpoints simples)

### Limitações Atuais

- Sem pool de threads (cria thread por conexão)
- Sem cache de respostas
- Sem compressão de dados
- HTTP/1.1 apenas (sem HTTP/2)

## 🛠️ Possíveis Melhorias

1. **Pool de Threads**: Implementar pool para reduzir overhead
2. **Cache**: Cache de respostas frequentes
3. **SSL/TLS**: Suporte a HTTPS
4. **Compressão**: gzip/deflate para respostas
5. **Persistência**: Conexões keep-alive
6. **WebSockets**: Suporte a comunicação bidirecional
7. **Configuração**: Arquivo de configuração externo
8. **Banco de Dados**: Integração com SQLite/PostgreSQL
9. **Middleware**: Sistema de middleware para processamento
10. **Rate Limiting**: Proteção contra abuse

## 🤝 Contribuindo

Sinta-se livre para melhorar o código! Algumas ideias:

- Adicionar mais endpoints
- Implementar autenticação
- Adicionar suporte a arquivos estáticos
- Melhorar o sistema de roteamento
- Adicionar testes unitários

## 📝 Licença

Este projeto é livre para uso educacional e comercial.

## 👨‍💻 Autor

Servidor Backend Robusto em C
Versão 1.0.0

---

## 📚 Recursos Adicionais

### Tutoriais Relacionados
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [The Linux Programming Interface](http://man7.org/tlpi/)
- [POSIX Threads Programming](https://computing.llnl.gov/tutorials/pthreads/)

### Documentação
- [man socket(2)](https://man7.org/linux/man-pages/man2/socket.2.html)
- [man pthread(3)](https://man7.org/linux/man-pages/man3/pthread_create.3.html)
- [HTTP/1.1 RFC 2616](https://tools.ietf.org/html/rfc2616)

---

**Divirta-se construindo! 🚀**