/**
  ******************************************************************************
  * file           : app_tcp_echo_server.c
  * brief          : This file provides code for a raw TCP echo server.
  ******************************************************************************
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "app_tcp_echo_server.h"

#include "app_config.h"

#include "lwip/mem.h"
#include "lwip/pbuf.h"
#include "lwip/tcp.h"

/* Private typedef -----------------------------------------------------------*/

typedef enum
{
  APP_TCP_ECHO_CLIENT_NONE,
  APP_TCP_ECHO_CLIENT_CONNECTED,
  APP_TCP_ECHO_CLIENT_CLOSING
} app_tcp_echo_connection_state_t;

typedef struct
{
  struct tcp_pcb *pcb;
  struct pbuf *pending_pbuf;
  app_tcp_echo_connection_state_t state;
} app_tcp_echo_connection_t;

/* Private variables ---------------------------------------------------------*/
static struct tcp_pcb *AppTcpEchoListener;
static app_tcp_echo_connection_t *AppTcpEchoClient;
static volatile err_t AppTcpEchoLastError = ERR_OK;

/* Private functions ---------------------------------------------------------*/
/**
  * @brief  Release a client context and its queued receive data.
  * @param  client Pointer to the client context, or NULL.
  * @note   A queued pbuf chain is owned by the client context until released
  *         here or consumed by AppTcpEchoSend().
  */
static void AppTcpEchoClientFree(app_tcp_echo_connection_t *client)
{
  if (client != NULL)
  {
    if (client->pending_pbuf != NULL)
    {
      pbuf_free(client->pending_pbuf);
    }
    mem_free(client);
  }
}

/**
  * @brief  Remove all raw TCP callbacks from a client protocol control block.
  * @param  pcb Pointer to the client TCP protocol control block.
  * @note   Detaching callbacks prevents LwIP from reusing a context after the
  *         application releases it during an active or deferred close.
  */
static void AppTcpEchoClientDetach(struct tcp_pcb *pcb)
{
  tcp_arg(pcb, NULL);
  tcp_recv(pcb, NULL);
  tcp_sent(pcb, NULL);
  tcp_err(pcb, NULL);
  tcp_poll(pcb, NULL, 0U);
}

/**
  * @brief  Release a client context and close its TCP protocol control block.
  * @param  pcb Pointer to the client TCP protocol control block.
  * @param  client Pointer to the client context owned by the protocol control block.
  * @retval ERR_OK The protocol control block closes normally.
  * @retval ERR_ABRT The close fails and the protocol control block is aborted.
  */
static err_t AppTcpEchoClientClose(struct tcp_pcb *pcb, app_tcp_echo_connection_t *client)
{
  err_t err;

  /** ########## Step 6 ##########
    * Closes the disconnected client and allows a later connection.
    */
  AppTcpEchoClientDetach(pcb);
  AppTcpEchoClient = NULL;
  AppTcpEchoClientFree(client);
  err = tcp_close(pcb);
  if (err != ERR_OK)
  {
    tcp_abort(pcb);
    PRINTF("[INFO] TCP client aborted\r\n");
    return ERR_ABRT;
  }
  PRINTF("[INFO] TCP client disconnected\r\n");
  return ERR_OK;
}

/**
  * @brief  Copy queued receive data into the TCP transmit queue.
  * @param  pcb Pointer to the client TCP protocol control block.
  * @param  client Pointer to the client context containing queued pbufs.
  * @note   Data remains queued when the TCP send buffer has insufficient
  *         capacity. Sent and poll callbacks retry the remaining chain.
  */
static void AppTcpEchoSend(struct tcp_pcb *pcb, app_tcp_echo_connection_t *client)
{
  err_t err = ERR_OK;

  while ((err == ERR_OK) && (client->pending_pbuf != NULL) && (client->pending_pbuf->len <= tcp_sndbuf(pcb)))
  {
    struct pbuf *pbuf = client->pending_pbuf;
    u16_t length = pbuf->len;

    err = tcp_write(pcb, pbuf->payload, length, TCP_WRITE_FLAG_COPY);

    if (err == ERR_OK)
    {
      client->pending_pbuf = pbuf->next;

      if (client->pending_pbuf != NULL)
      {
        pbuf_ref(client->pending_pbuf);
      }

      pbuf_free(pbuf);
      tcp_recved(pcb, length);
      PRINTF("[INFO] TCP echoed %u bytes\r\n", (unsigned int)length);
    }
  }

  if (err == ERR_OK)
  {
    tcp_output(pcb);
  }
}

/**
  * @brief  Release application state after an asynchronous TCP error.
  * @param  arg Pointer to the client context supplied through tcp_arg().
  * @param  err LwIP error that invalidated the connection.
  * @note   LwIP already releases the protocol control block before invoking
  *         this callback, so only application-owned resources are released.
  */
static void AppTcpEchoError(void *arg, err_t err)
{
  app_tcp_echo_connection_t *client = (app_tcp_echo_connection_t *)arg;

  AppTcpEchoLastError = err;
  if (client == NULL)
  {
    return;
  }
  if (AppTcpEchoClient == client)
  {
    AppTcpEchoClient = NULL;
  }
  AppTcpEchoClientFree(client);
  PRINTF("[ERROR] TCP echo connection error: %d\r\n", (int)err);
}

/**
  * @brief  Retry queued transmission or complete a deferred client close.
  * @param  arg Pointer to the client context supplied through tcp_arg().
  * @param  pcb Pointer to the client TCP protocol control block.
  * @retval ERR_OK The connection remains active.
  * @retval ERR_ABRT The client context is invalid or the close is aborted.
  */
static err_t AppTcpEchoPoll(void *arg, struct tcp_pcb *pcb)
{
  app_tcp_echo_connection_t *client = (app_tcp_echo_connection_t *)arg;

  if (client == NULL)
  {
    tcp_abort(pcb);
    return ERR_ABRT;
  }

  if (client->pending_pbuf != NULL)
  {
    AppTcpEchoSend(pcb, client);
  }
  if ((client->state == APP_TCP_ECHO_CLIENT_CLOSING) && (client->pending_pbuf == NULL))
  {
    return AppTcpEchoClientClose(pcb, client);
  }
  return ERR_OK;
}

/**
  * @brief  Continue queued transmission after TCP acknowledges sent data.
  * @param  arg Pointer to the client context supplied through tcp_arg().
  * @param  pcb Pointer to the client TCP protocol control block.
  * @param  length Number of acknowledged bytes.
  * @retval ERR_OK The connection remains active or closes normally.
  * @retval ERR_VAL The client context is invalid.
  */
static err_t AppTcpEchoSent(void *arg, struct tcp_pcb *pcb, u16_t length)
{
  app_tcp_echo_connection_t *client = (app_tcp_echo_connection_t *)arg;

  LWIP_UNUSED_ARG(length);
  if (client == NULL)
  {
    return ERR_VAL;
  }

  if (client->pending_pbuf != NULL)
  {
    AppTcpEchoSend(pcb, client);
  }
  if ((client->state == APP_TCP_ECHO_CLIENT_CLOSING) && (client->pending_pbuf == NULL))
  {
    return AppTcpEchoClientClose(pcb, client);
  }
  return ERR_OK;
}

/**
  * @brief  Queue received TCP data for echo transmission.
  * @param  arg Pointer to the client context supplied through tcp_arg().
  * @param  pcb Pointer to the client TCP protocol control block.
  * @param  pbuf Received pbuf chain, or NULL when the peer closes its stream.
  * @param  err Receive status reported by LwIP.
  * @return LwIP callback status for receive, close, or error processing.
  * @note   Ownership of a valid pbuf transfers to the client context until the
  *         data is copied to TCP or released on an error path.
  */
static err_t AppTcpEchoReceive(void *arg, struct tcp_pcb *pcb, struct pbuf *pbuf, err_t err)
{
  app_tcp_echo_connection_t *client = (app_tcp_echo_connection_t *)arg;

  if (client == NULL)
  {
    if (pbuf != NULL)
    {
      pbuf_free(pbuf);
    }
    return ERR_VAL;
  }
  if (pbuf == NULL)
  {
    client->state = APP_TCP_ECHO_CLIENT_CLOSING;
    if (client->pending_pbuf == NULL)
    {
      return AppTcpEchoClientClose(pcb, client);
    }
    AppTcpEchoSend(pcb, client);
    return ERR_OK;
  }
  if (err != ERR_OK)
  {
    pbuf_free(pbuf);
    return err;
  }

  /** ########## Step 5 ##########
    * Echoes received TCP data through the raw API callbacks.
    */
  if (client->pending_pbuf == NULL)
  {
    client->pending_pbuf = pbuf;
  }
  else
  {
    pbuf_cat(client->pending_pbuf, pbuf);
  }
  AppTcpEchoSend(pcb, client);
  PRINTF("[INFO] TCP received %u bytes\r\n", (unsigned int)pbuf->tot_len);
  return ERR_OK;
}

/**
  * @brief  Allocate and register the context for a new TCP client.
  * @param  arg Listener callback argument, unused by this single-client server.
  * @param  new_pcb Pointer to the accepted TCP protocol control block.
  * @param  err Accept status reported by LwIP.
  * @retval ERR_OK The client context and callbacks are registered.
  * @retval ERR_VAL The accepted protocol control block is invalid.
  * @retval ERR_ABRT The server is busy or cannot allocate a client context.
  */
static err_t AppTcpEchoAccept(void *arg, struct tcp_pcb *new_pcb, err_t err)
{
  app_tcp_echo_connection_t *client;

  /** ########## Step 4 ##########
    * Accepts one TCP client connection on the configured server port.
    */
  LWIP_UNUSED_ARG(arg);
  if ((err != ERR_OK) || (new_pcb == NULL))
  {
    return ERR_VAL;
  }
  if (AppTcpEchoClient != NULL)
  {
    tcp_abort(new_pcb);
    return ERR_ABRT;
  }

  client = (app_tcp_echo_connection_t *)mem_malloc(sizeof(*client));
  if (client == NULL)
  {
    tcp_abort(new_pcb);
    return ERR_ABRT;
  }

  client->pcb = new_pcb;
  client->pending_pbuf = NULL;
  client->state = APP_TCP_ECHO_CLIENT_CONNECTED;
  AppTcpEchoClient = client;
  tcp_arg(new_pcb, client);
  tcp_recv(new_pcb, AppTcpEchoReceive);
  tcp_sent(new_pcb, AppTcpEchoSent);
  tcp_err(new_pcb, AppTcpEchoError);
  tcp_poll(new_pcb, AppTcpEchoPoll, APP_TCP_ECHO_SERVER_POLL_INTERVAL);
  PRINTF("[INFO] TCP client connected\r\n");
  return ERR_OK;
}

/**
  * @brief  Create, bind, and start the IPv4 TCP echo listener.
  * @retval EXEC_STATUS_OK The listener accepts incoming client connections.
  * @retval EXEC_STATUS_ERROR Listener allocation, binding, or setup fails.
  */
app_status_t app_tcp_echo_server_start(void)
{
  err_t err;

  AppTcpEchoListener = tcp_new_ip_type(IPADDR_TYPE_V4);
  if (AppTcpEchoListener == NULL)
  {
    return EXEC_STATUS_ERROR;
  }
  err = tcp_bind(AppTcpEchoListener, IP_ANY_TYPE, APP_TCP_ECHO_SERVER_PORT);
  if (err != ERR_OK)
  {
    tcp_abort(AppTcpEchoListener);
    AppTcpEchoListener = NULL;
    return EXEC_STATUS_ERROR;
  }
  AppTcpEchoListener = tcp_listen_with_backlog(AppTcpEchoListener, APP_TCP_ECHO_SERVER_BACKLOG);
  if (AppTcpEchoListener == NULL)
  {
    return EXEC_STATUS_ERROR;
  }
  tcp_accept(AppTcpEchoListener, AppTcpEchoAccept);
  PRINTF("[INFO] TCP echo server listening on port %u\r\n", APP_TCP_ECHO_SERVER_PORT);

  return EXEC_STATUS_OK;
}

/**
  * @brief  Close the active client and stop the TCP echo listener.
  * @note   The function releases application connection state before closing
  *         the listener and can be called when no client is connected.
  */
void app_tcp_echo_server_stop(void)
{
  if (AppTcpEchoClient != NULL)
  {
    AppTcpEchoClientClose(AppTcpEchoClient->pcb, AppTcpEchoClient);
  }
  if (AppTcpEchoListener != NULL)
  {
    tcp_close(AppTcpEchoListener);
    AppTcpEchoListener = NULL;
  }
}