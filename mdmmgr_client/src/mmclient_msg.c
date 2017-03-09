/******************************************************************************

                     M M C L I E N T _ M S G . C

Copyright (c) 2017, The Linux Foundation. All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are
met:
    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.
    * Redistributions in binary form must reproduce the above
      copyright notice, this list of conditions and the following
      disclaimer in the documentation and/or other materials provided
      with the distribution.
    * Neither the name of The Linux Foundation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

******************************************************************************/
#ifdef FEATURE_DATAOSS_TARGET_MCTM
/*============================================================================
                             INCLUDE FILES
============================================================================*/
#include <string.h>

#include "mmclient_msg.h"
#include "mmclient_util.h"

/*============================================================================
                           LOCAL DECLARATIONS
============================================================================*/
static mmclient_client_id_t client_id = MMCLIENT_INVALID_CLIENT_ID;

typedef struct
{
  mmclient_msg_id_t msg_id;
  char *method_name;
} mmclient_msg_tbl_t;

mmclient_msg_tbl_t mmclient_msg_tbl[] =
{
  { MSG_ID_NAD_GET_NUM_NAD_INSTANCES_REQ, METHOD_GET_NUM_NAD_INSTANCES },
  { MSG_ID_NAD_GET_NAD_HNDL_REQ,          METHOD_GET_NAD_HANDLE },
  { MSG_ID_NAD_GET_NAD_STATUS_REQ,        METHOD_GET_NAD_STATUS },
  { MSG_ID_NAD_RELEASE_NAD_HNDL_REQ,      METHOD_RELEASE_NAD_HANDLE },
  { MSG_ID_NAD_SYS_IND,                   SIGNAL_NAD_SYS_IND },
  { MSG_ID_NAD_STATUS_CHANGE_IND,         SIGNAL_NAD_STATUS_CHANGE_IND },
  { MSG_ID_DATA_GET_SRVC_HNDL_REQ,        METHOD_DATA_GET_SRVC_HNDL },
  { MSG_ID_DATA_START_CALL_REQ,           METHOD_DATA_START_CALL },
  { MSG_ID_DATA_STOP_CALL_REQ,            METHOD_DATA_STOP_CALL },
  { MSG_ID_DATA_RELEASE_SRVC_HNDL_REQ,    METHOD_DATA_RELEASE_SRVC_HNDL },
  { MSG_ID_DATA_GET_CURR_BEARER_TECH_REQ, METHOD_DATA_GET_CURR_BEARER_TECH },
  { MSG_ID_MDMMGR_CLIENT_DISCONNECT,      METHOD_MDMMGR_CLIENT_DISCONNECT }
};

#define MAX_MSGS (sizeof(mmclient_msg_tbl) / sizeof(mmclient_msg_tbl[0]))

/*============================================================================
  FUNCTION: mmclient_lookup_method_name
============================================================================*/
/*!
@brief
  Lookup local message ID table for method name
*/
/*==========================================================================*/
static char* mmclient_lookup_method_name(mmclient_msg_id_t msg_id)
{
  unsigned int i = 0;
  for (i = 0; i < MAX_MSGS; i++)
  {
    if (mmclient_msg_tbl[i].msg_id == msg_id)
    {
      return mmclient_msg_tbl[i].method_name;
    }
  }

  MMCLIENT_LOG_ERR("%s(): no matching method/signal name found for msg_id [%d]\n",
                   __func__, msg_id);
  return NULL;
}

/*============================================================================
  FUNCTION: mmclient_dbus_encode_msg_as_byte_array
============================================================================*/
/*!
@brief
  Helper function to encode DBus messages into a byte array

@arg iter        - Main DBus message iterator to which the sub-iterators are
                   appended
@arg msg_payload - The payload to encode
@arg msg_len     - The length of the payload

@return
  MM_SUCCESS
  MM_FAILURE

@note
  Dependencies
    - In order to encode the message into DBUS_TYPE_BYTE array we need to
    ensure that the data being encoded is a packed structure i.e. has a
    defined length
*/
/*==========================================================================*/
static int mmclient_dbus_encode_msg_as_byte_array
(
  DBusMessageIter  *iter,
  unsigned char    *msg_payload,
  int              msg_len
)
{
  int rc = MM_FAILURE;
  DBusMessageIter iter_array;

  if (!iter || !msg_payload)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!\n", __func__);
    goto bail;
  }

  /* Encode the header information as a byte array
     We need to specify the signature argument when initializing an array type iterator */
  if (!dbus_message_iter_open_container(iter, DBUS_TYPE_ARRAY, "y", &iter_array))
  {
    MMCLIENT_LOG_ERR("%s(): failed to open sub-container for array!\n", __func__);
    goto bail;
  }

  dbus_message_iter_append_fixed_array(&iter_array, DBUS_TYPE_BYTE, &msg_payload, msg_len);
  dbus_message_iter_close_container(iter, &iter_array);

  rc = MM_SUCCESS;

bail:
  return rc;
}

/*============================================================================
  FUNCTION: mmclient_dbus_decode_msg_as_byte_array
============================================================================*/
/*!
@brief
  Helper function to decode DBus messages encoded as byte array

@arg iter          - Main DBus message iterator to which the sub-iterators are
                     appended
@arg **msg_payload - Pointer to store the decoded information
@arg exp_msg_len   - Expected receive payload length

@return
  MM_SUCCESS
  MM_FAILURE

@note
  Dependencies
    - In order to encode the message into DBUS_TYPE_BYTE array we need to
    ensure that the data being encoded is a packed structure i.e. has a
    defined length
*/
/*==========================================================================*/
static int mmclient_dbus_decode_msg_as_byte_array
(
  DBusMessageIter  *iter,
  unsigned char    **msg_payload,
  int              exp_msg_len
)
{
  int rc = MM_FAILURE;
  int recv_msg_len = 0;
  DBusMessageIter iter_array;

  if (!iter)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!\n", __func__);
    goto bail;
  }

  /* While encoding the main outer iterator was of DBUS_TYPE_ARRAY */
  if (DBUS_TYPE_ARRAY != dbus_message_iter_get_arg_type(iter))
  {
    MMCLIENT_LOG_ERR("%s(): unexpected argument type! [%d]\n",
                     __func__, dbus_message_iter_get_arg_type(iter));
    goto bail;
  }

  /* After confirming the main argument type to be that of DBUS_TYPE_ARRAY we need to see whether
     the internal element type is indeed of DBUS_TYPE_BYTE */
  if (DBUS_TYPE_BYTE != dbus_message_iter_get_element_type(iter))
  {
    MMCLIENT_LOG_ERR("%s(): invalid element type received! Expecting "
                     "DBUS_TYPE_BYTE [%d] but received [%d]\n",
                     __func__, DBUS_TYPE_BYTE, dbus_message_iter_get_element_type(iter));
    goto bail;
  }

  /* Read the data into the payload pointer */
  MMCLIENT_LOG_LOW("%s(): decoding message...\n", __func__);
  dbus_message_iter_recurse(iter, &iter_array);

  /* Decode the received message into the msg_payload pointer */
  dbus_message_iter_get_fixed_array(&iter_array, msg_payload, &recv_msg_len);

  if (recv_msg_len != exp_msg_len)
  {
    MMCLIENT_LOG_ERR("%s(): expected len [%d] and don't match received len [%d]\n",
                     __func__, exp_msg_len, recv_msg_len);
    goto bail;
  }

  rc = MM_SUCCESS;

bail:
  return rc;
}

/*============================================================================
  FUNCTION: mmclient_process_nad_srvc_msgs
============================================================================*/
/*!
@brief
  Helper function to process NAD service related messages
*/
/*==========================================================================*/
static int mmclient_process_nad_srvc_msgs
(
  mmclient_msg_id_t     msg_id,
  mmclient_enc_type_t   enc_type,
  DBusMessageIter       *args,
  void                  *data
)
{
  int rc = MM_FAILURE;
  unsigned char *msg_data;                 /* Used to encode and decode messages as bytes */
  uint32_t num_nads;
  char *nad_hndl = NULL;
  mmclient_nad_inst_t nad_inst;
  mmclient_nad_status_t nad_status;
  mmclient_status_t nad_rel_status;
  nad_cb_info_t nad_ind;
  DBusMessageIter iter_struct;

  if (MSG_ID_INVALID == msg_id || !args)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!\n", __func__);
    goto bail;
  }

  /* Data parameter can be NULL for certain types of messages */
  if (!data && !( (MSG_ID_NAD_GET_NUM_NAD_INSTANCES_REQ == msg_id) && (TYPE_ENCODE == enc_type) ))
  {
    MMCLIENT_LOG_ERR("%s(): invalid input parameters!\n", __func__);
    goto bail;
  }

  switch (msg_id)
  {
  case MSG_ID_NAD_GET_NUM_NAD_INSTANCES_REQ:
    {
      /* Nothing to do */
    }

    break; /* case MSG_ID_NAD_GET_NUM_NAD_INSTANCES_REQ */

  case MSG_ID_NAD_GET_NUM_NAD_INSTANCES_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        /* Encode the response for the MSG_ID_NAD_GET_NUM_NAD_INSTANCES message */
        num_nads = *((uint32_t*) data);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT32, &num_nads))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response message for NAD service msg_id [%d]!",
                         __func__, MSG_ID_NAD_GET_NUM_NAD_INSTANCES_RESP);
          goto bail;
        }
      } /* encode */
      else if (TYPE_DECODE == enc_type)
      {
        /* Decode the response for the MSG_ID_NAD_GET_NUM_NAD_INSTANCES message */
        if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &num_nads);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected error!\n", __func__);
          goto bail;
        }

        /* Copy the response into the structure passed by client */
        *( (uint32_t*) data ) = num_nads;
      } /* decode */
    }

    break; /* case MSG_ID_NAD_GET_NUM_NAD_INSTANCES_RESP */

  case MSG_ID_NAD_GET_NAD_HNDL_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        nad_inst = *((mmclient_nad_inst_t*) data);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nad_inst))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode request msg for srvc_id [%d]:msg_id [%d]!\n",
                         __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      }
      else if (TYPE_DECODE == enc_type)
      {
        /* Read NAD instance information */
        if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &nad_inst);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
          goto bail;
        }

        *( (mmclient_nad_inst_t*) data) = nad_inst;
      }
    }

    break; /* MSG_ID_NAD_GET_NAD_HNDL_REQ */

  case MSG_ID_NAD_GET_NAD_HNDL_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
           as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        nad_hndl = (char*) data;
        MMCLIENT_LOG_LOW("%s(): NAD handle: %s\n", __func__, nad_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nad_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      }
      else if (TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
           as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &nad_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        /* TODO: Replace all magic numbers */
        strncpy(((char *) data), nad_hndl, 25);
      }
    }

    break; /* case MSG_ID_NAD_GET_NAD_HNDL_RESP */

  case MSG_ID_NAD_GET_NAD_STATUS_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        /* Send the NAD handle */
        nad_hndl = (char*) data;
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nad_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      }

      if (TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_STRING == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &nad_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        /* TODO: Replace all magic numbers */
        strncpy(((char *) data), nad_hndl, 25);
      }
    }

    break; /* case MSG_ID_NAD_GET_NAD_STATUS_REQ */

  case MSG_ID_NAD_GET_NAD_STATUS_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        nad_status = *((mmclient_nad_status_t*) data);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nad_status))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      }

      if (TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &nad_status);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
          goto bail;
        }

        *( (mmclient_nad_status_t*) data) = nad_status;
      }
    }

    break; /* case MSG_ID_NAD_GET_NAD_STATUS_RESP */

  case MSG_ID_NAD_RELEASE_NAD_HNDL_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        /* Send the NAD handle */
        nad_hndl = (char*) data;
        MMCLIENT_LOG_MED("%s(): Encoding NAD hndl: %s\n", __func__, nad_hndl);

        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nad_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      }

      if (TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_STRING == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &nad_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        strncpy(((char *) data), nad_hndl, 25);
      }
    }

    break; /* case MSG_ID_NAD_RELEASE_NAD_HNDL_REQ */

  case MSG_ID_NAD_RELEASE_NAD_HNDL_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        nad_rel_status = *((mmclient_status_t*) data);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nad_rel_status))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      }

      if (TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &nad_rel_status);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
          goto bail;
        }

        *( (mmclient_status_t*) data) = nad_rel_status;
      }
    }

    break; /* case MSG_ID_NAD_RELEASE_NAD_HNDL_RESP */

  case MSG_ID_NAD_SYS_IND:
    {
      if (TYPE_ENCODE == enc_type)
      {
        unsigned char buffer[sizeof(nad_cb_info_t)];
        nad_ind = *((nad_cb_info_t*) data);

        memcpy(buffer, &nad_ind, sizeof(nad_cb_info_t));
        msg_data = (unsigned char*) buffer;

        if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args, msg_data,
                                                                 sizeof(nad_cb_info_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode message!\n", __func__);
          goto bail;
        }
      }

      if (TYPE_DECODE == enc_type)
      {
        if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args, &msg_data,
                                                                 sizeof(nad_cb_info_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to decode message!\n", __func__);
          goto bail;
        }

        nad_ind = *((nad_cb_info_t*) msg_data);
      } /* Type decode*/

      /* Copy the content locally */
      *( (nad_cb_info_t*) data) = nad_ind;

    } /* MSG_ID_NAD_SYS_IND */

    break;

  case MSG_ID_NAD_STATUS_CHANGE_IND:
    {
      if (TYPE_ENCODE == enc_type)
      {
        unsigned char buffer[sizeof(nad_cb_info_t)];
        nad_ind = *((nad_cb_info_t*) data);

        memcpy(buffer, &nad_ind, sizeof(nad_cb_info_t));
        msg_data = (unsigned char*) buffer;

        if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args, msg_data,
                                                                 sizeof(nad_cb_info_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode message!\n", __func__);
          goto bail;
        }
      }

      if (TYPE_DECODE == enc_type)
      {
        if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args, &msg_data,
                                                                 sizeof(nad_cb_info_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to decode messag!\n", __func__);
          goto bail;
        }

        if (!msg_data)
        {
          MMCLIENT_LOG_ERR("%s(): msg_data is NULL!\n", __func__);
          goto bail;
        }

        nad_ind = *((nad_cb_info_t*) msg_data);
      } /* Type decode*/

      /* Copy the content locally */
      *( (nad_cb_info_t*) data) = nad_ind;

    } /* MSG_ID_NAD_STATUS_CHANGE_IND */

    break;

  } /* switch (msg_id) */

  rc = MM_SUCCESS;

bail:
  return rc;
}

/*============================================================================
  FUNCTION: mmclient_process_data_srvc_msgs
============================================================================*/
/*!
@brief
  Helper function to process data service related messages
*/
/*==========================================================================*/
static int mmclient_process_data_srvc_msgs
(
  mmclient_msg_id_t     msg_id,
  mmclient_enc_type_t   enc_type,
  DBusMessageIter       *args,
  void                  *data
)
{
  int rc = MM_FAILURE;

  if (MSG_ID_INVALID == msg_id || !args || !data)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!", __func__);
    goto bail;
  }

  switch (msg_id)
  {
  case MSG_ID_DATA_GET_SRVC_HNDL_REQ:
    {

    }

    break; /* case MSG_ID_DATA_GET_SRVC_HNDL_REQ */

  case MSG_ID_DATA_GET_SRVC_HNDL_RESP:
    {

    }

    break; /* case MSG_ID_DATA_GET_SRVC_HNDL_RESP */

  case MSG_ID_DATA_START_CALL_REQ:
    {

    }

    break; /* case MSG_ID_DATA_START_CALL_REQ */

  case MSG_ID_DATA_START_CALL_RESP:
    {

    }

    break; /* case MSG_ID_DATA_START_CALL_RESP */

  case MSG_ID_DATA_STOP_CALL_REQ:
    {

    }

    break; /* case MSG_ID_DATA_STOP_CALL_REQ */

  case MSG_ID_DATA_STOP_CALL_RESP:
    {

    }

    break; /* case MSG_ID_DATA_STOP_CALL_RESP */

  case MSG_ID_DATA_RELEASE_SRVC_HNDL_REQ:
    {

    }

    break; /* case MSG_ID_DATA_RELEASE_SRVC_HNDL_REQ */

  case MSG_ID_DATA_RELEASE_SRVC_HNDL_RESP:
    {

    }

    break; /* case MSG_ID_DATA_RELEASE_SRVC_HNDL_RESP */

  case MSG_ID_DATA_GET_CURR_BEARER_TECH_REQ:
    {

    }

    break; /* case MSG_ID_DATA_GET_CURR_BEARER_TECH_REQ */

  case MSG_ID_DATA_GET_CURR_BEARER_TECH_RESP:
    {

    }

    break; /* case MSG_ID_DATA_GET_CURR_BEARER_TECH_RESP */

  } /* switch (msg_id) */

  rc = MM_SUCCESS;

bail:
  return rc;
}

/*============================================================================
                           GLOBAL DEFINITIONS
============================================================================*/

/*============================================================================
  FUNCTION: mmclient_get_client_id
============================================================================*/
/*!
@brief
  Returns the client ID received from the server or INVALID if none not set
*/
/*==========================================================================*/
mmclient_client_id_t mmclient_get_client_id(void)
{
  return client_id;
}

/*============================================================================
  FUNCTION: mmclient_get_msg_hdr
============================================================================*/
/*!
@brief
  Prepares an empty message header
*/
/*==========================================================================*/
mmclient_msg_hdr_t* mmclient_get_msg_hdr(void)
{
  mmclient_msg_hdr_t *msg_hdr = NULL;

  msg_hdr = (mmclient_msg_hdr_t*) malloc(sizeof(mmclient_msg_hdr_t));
  if (!msg_hdr)
  {
    MMCLIENT_LOG_ERR("%s(): failed to allocate memory for msg header!\n", __func__);
    goto bail;
  }

  memset(msg_hdr, 0, sizeof(mmclient_msg_hdr_t));

  msg_hdr->srvc_id = SRVC_ID_INVALID;
  msg_hdr->msg_id = MSG_ID_INVALID;
  msg_hdr->client_id = MMCLIENT_INVALID_CLIENT_ID;

bail:
  return msg_hdr;
}

/*============================================================================
  FUNCTION: mmclient_free_msg_hdr
============================================================================*/
/*!
@brief
  Frees the message header
*/
/*==========================================================================*/
void mmclient_free_msg_hdr
(
  mmclient_msg_hdr_t *msg_hdr
)
{
  if (msg_hdr)
  {
    free(msg_hdr);
  }
}

/*============================================================================
  FUNCTION: mmclient_dbus_encode_hdr
============================================================================*/
/*!
@brief
  Encodes the message header into DBus format
*/
/*==========================================================================*/
int mmclient_dbus_encode_hdr
(
  DBusMessageIter    *args,
  mmclient_msg_hdr_t *msg_hdr
)
{
  int rc = MM_FAILURE;
  DBusMessageIter iter_struct;

  if (!args && !msg_hdr)
  {
    goto bail;
  }

  MMCLIENT_LOG_LOW("%s(): srvc_id [%d], msg_id [%d], client_id [%d]\n",
             __func__, msg_hdr->srvc_id, msg_hdr->msg_id, msg_hdr->client_id);

  /* Open container for struct
     srvc_id - DBUS_TYPE_INT32 -> i
     msg_id - DBUS_TYPE_UINT32 -> i
     client_id - DBUS_TYPE_UINT16 -> q */
  dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct);

  dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &msg_hdr->srvc_id);
  dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &msg_hdr->msg_id);
  dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT16, &msg_hdr->client_id);

  /* Close the container */
  dbus_message_iter_close_container(args, &iter_struct);

  MMCLIENT_LOG_LOW("%s(): complete\n", __func__);

  rc = MM_SUCCESS;

bail:
  return rc;
}

/*============================================================================
  FUNCTION: mmclient_dbus_decode_hdr
============================================================================*/
/*!
@brief
  Decodes header information from DBus message
*/
/*==========================================================================*/
mmclient_msg_hdr_t* mmclient_dbus_decode_hdr
(
  DBusMessage     *msg,
  DBusMessageIter *iter
)
{
  mmclient_msg_hdr_t* msg_hdr = NULL;
  DBusMessageIter iter_struct;

  if (!iter && !msg)
  {
    MMCLIENT_LOG_ERR("%s(): invalid arguments!\n", __func__);
    goto bail;
  }

  msg_hdr = mmclient_get_msg_hdr();
  if (!msg_hdr)
  {
    MMCLIENT_LOG_ERR("%s(): could not allocate message header!\n", __func__);
    goto bail;
  }

  MMCLIENT_LOG_LOW("%s(): decoding...\n", __func__);

  /* Step through the main iterator to reach the sub-iterators */
  if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(iter))
  {
    MMCLIENT_LOG_LOW("%s(): begin decoding header...\n", __func__);

    /* Initialize iterator for struct by recursing inside the main iterator */
    dbus_message_iter_recurse(iter, &iter_struct);

    if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(&iter_struct))
    {
      dbus_message_iter_get_basic(&iter_struct, &msg_hdr->srvc_id);
      /* Move to the next data */
      dbus_message_iter_next(&iter_struct);

      /* Argument 2 is int32 */
      if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(&iter_struct))
      {
        dbus_message_iter_get_basic(&iter_struct, &msg_hdr->msg_id);
        /* Move to the next data */
        dbus_message_iter_next(&iter_struct);

        /* Argument 3 is uint16_t */
        if (DBUS_TYPE_UINT16 == dbus_message_iter_get_arg_type(&iter_struct))
        {
          dbus_message_iter_get_basic(&iter_struct, &msg_hdr->client_id);
        }
      }
    }

    /* Move to the next argument in the main iterator */
    if (dbus_message_iter_has_next(iter))
    {
      MMCLIENT_LOG_LOW("%s(): header decoding complete, move to the next data\n", __func__);
      dbus_message_iter_next(iter);
    }
  }

bail:
  return msg_hdr;
}

/*============================================================================
  FUNCTION: mmclient_dbus_get_msg
============================================================================*/
/*!
@brief
  Helper method to return a DBusMessage object

@arg msg_type - to determine the type of message (request/response/signal)
@arg method_name - the name of the method to be invoked
@arg req_msg - if we need to construct a response message based on the request
               message
*/
/*==========================================================================*/
DBusMessage* mmclient_dbus_get_msg
(
  mmclient_msg_type_t  msg_type,
  mmclient_msg_id_t    msg_id,
  DBusMessage          *req_msg
)
{
  DBusMessage *msg = NULL;
  char *method_name = NULL;

  switch (msg_type)
  {
  case TYPE_REQUEST:
    {
      /* Lookup local method table to find the method name to be used for DBus RPC invocation */
      method_name = mmclient_lookup_method_name(msg_id);
      if (!method_name)
      {
        MMCLIENT_LOG_ERR("%s(): could not lookup method name for message [%d]\n", __func__, msg_id);
        goto bail;
      }

      msg = dbus_message_new_method_call(MM_SERVER_NAME,
                                         MM_SERVER_OBJECT_PATH,
                                         MM_SERVER_INTERFACE_NAME,
                                         method_name);
      if (!msg)
      {
        MMCLIENT_LOG_ERR("%s(): failed to acquire message object!\n", __func__);
        goto bail;
      }
    }

    break;

  case TYPE_RESPONSE:
    {
      if (!req_msg)
      {
        MMCLIENT_LOG_ERR("%s(): enc_type requires a valid request message object to be passed!\n",
                   __func__);
        goto bail;
      }

      msg = dbus_message_new_method_return(req_msg);

      if (!msg)
      {
        MMCLIENT_LOG_ERR("%s(): failed to acquire message object!\n", __func__);
        goto bail;
      }
    }

    break;

  case TYPE_INDICATION:
    {
      method_name = mmclient_lookup_method_name(msg_id);
      if (!method_name)
      {
        MMCLIENT_LOG_ERR("%s(): could not lookup method name for message [%d]\n", __func__, msg_id);
        goto bail;
      }

      msg = dbus_message_new_signal(MM_SERVER_OBJECT_PATH,
                                    MM_SERVER_INTERFACE_NAME,
                                    method_name);

      if (!msg)
      {
        MMCLIENT_LOG_ERR("%s(): failed to acquire signal message object!\n", __func__);
        goto bail;
      }
    }

    break;

  default:
    MMCLIENT_LOG_ERR("%s(): unknown message type [%d]\n", __func__, msg_type);
    break;
  }

bail:
  return msg;
}

/* In order to keep the IPC module self contained we need to implement a common
   encode and decode function for DBus IPC and keep it localized within this file
   instead of sprinkling the modem manager module with intermittent DBus specific
   APIs. In case we decide to have simultaneous IPC mechanisms in place or fully
   migrate to another IPC mechanism we need not change all the source files
   within modem manager */
/*============================================================================
  FUNCTION: mmclient_dbus_encode_msg
============================================================================*/
/*!
@brief
  Encodes the message in DBus format
*/
/*==========================================================================*/
int mmclient_dbus_encode_msg
(
  mmclient_msg_hdr_t    *msg_hdr,
  mmclient_enc_type_t   enc_type,
  DBusMessage           *msg,
  DBusMessageIter       *args,
  void                  *data,
  DBusError             *err
)
{
  int rc = MM_FAILURE;

  mmclient_srvc_id_t srvc_id;
  mmclient_msg_id_t msg_id;

  if (!msg_hdr || !args || !err)
  {
    MMCLIENT_LOG_ERR("%s(): invalid input parameters!\n", __func__);
    goto bail;
  }

  srvc_id = msg_hdr->srvc_id;
  msg_id = msg_hdr->msg_id;

  if (SRVC_ID_INVALID == srvc_id || SRVC_ID_MAX == srvc_id || MSG_ID_INVALID == msg_id)
  {
    MMCLIENT_LOG_ERR("%s(): invalid service id [%d]!\n", __func__, srvc_id);
    goto bail;
  }

  MMCLIENT_LOG_LOW("%s(): encoding begin...\n", __func__);

  switch (srvc_id)
  {
  case SRVC_ID_NAD:
    rc = mmclient_process_nad_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to encode NAD message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_DATA_CALL:
    rc = mmclient_process_data_srvc_msgs(msg_id, enc_type, args, data);
    break;

  case SRVC_ID_PROFILE:
    break;

  case SRVC_ID_NW_REG:
    break;

  case SRVC_ID_SIM:
    break;

  case SRVC_ID_DEVICE:
    break;

  case SRVC_ID_DATA_SYSTEM:
    break;

  case SRVC_ID_MDMMGR:
    /* There is no message as of now which requires encoding and decoding for
       modem manager service */
    rc = MM_SUCCESS;
    break;

  default:
    MMCLIENT_LOG_ERR("%s(): unknown srvc_id [%d]", __func__, srvc_id);
    goto bail;
  }

  MMCLIENT_LOG_LOW("%s(): complete\n", __func__);

bail:
  return rc;
}

/*=================================================================================
  FUNCTION: mmclient_dbus_decode_msg
=================================================================================*/
/*!
@brief
  Encodes the message in DBus format
*/
/*===============================================================================*/
int mmclient_dbus_decode_msg
(
  mmclient_msg_hdr_t    *msg_hdr,
  mmclient_enc_type_t   enc_type,
  DBusMessage           *msg,
  DBusMessageIter       *args,
  void                  *data,
  DBusError             *err
)
{
  int rc = MM_FAILURE;
  mmclient_srvc_id_t    srvc_id;
  mmclient_msg_id_t     msg_id;
  mmclient_client_id_t  client_id;

  srvc_id = msg_hdr->srvc_id;
  msg_id = msg_hdr->msg_id;
  client_id = msg_hdr->client_id;

  if (!data || !msg || !args || !msg_hdr)
  {
    MMCLIENT_LOG_ERR("%s(): invalid parameters!\n", __func__);
    goto bail;
  }

  /* Bounds checking */
  if (SRVC_ID_INVALID == srvc_id || SRVC_ID_MAX == srvc_id)
  {
    MMCLIENT_LOG_ERR("%s(): invalid service id [%d]!\n", __func__, srvc_id);
    goto bail;
  }

  MMCLIENT_LOG_LOW("%s(): srvc_id [%d], msg_id [%d], client_id [%d]\n",
             __func__, srvc_id, msg_id, client_id);

  switch (srvc_id)
  {
  case SRVC_ID_NAD:
    rc = mmclient_process_nad_srvc_msgs(msg_id, enc_type, args, data);
    break;

  case SRVC_ID_DATA_CALL:
    rc = mmclient_process_data_srvc_msgs(msg_id, enc_type, args, data);
    break;

  case SRVC_ID_PROFILE:
    break;

  case SRVC_ID_NW_REG:
    break;

  case SRVC_ID_SIM:
    break;

  case SRVC_ID_DEVICE:
    break;

  case SRVC_ID_DATA_SYSTEM:
    break;

  case SRVC_ID_MDMMGR:
    /* There is no message as of now which requires encoding and decoding for
       modem manager service */
    rc = MM_SUCCESS;
    break;

  default:
    MMCLIENT_LOG_ERR("%s(): unknown srvc_id [%d]", __func__, srvc_id);
    goto bail;
  }

  rc = MM_SUCCESS;
  MMCLIENT_LOG_LOW("%s(): complete\n", __func__);

bail:
  return rc;
}

/*=================================================================================
  FUNCTION: mmclient_dbus_send_msg
=================================================================================*/
/*!
@brief
  Send via message via DBus
*/
/*===============================================================================*/
int mmclient_dbus_send_msg
(
  DBusConnection        *conn,
  DBusMessage           *msg,
  mmclient_msg_hdr_t    *hdr,
  mmclient_enc_type_t   enc_type,
  void                  *data
)
{
  int rc = MM_FAILURE;
  DBusMessageIter args;
  DBusError error;

  if (!conn || !hdr || !msg)
  {
    MMCLIENT_LOG_ERR("%s(): invalid input params!\n", __func__);
    return rc;
  }

  dbus_error_init(&error);

  /* Prepare the header */
  /* Prepare request message arguments */
  dbus_message_iter_init_append(msg, &args);
  if (MM_SUCCESS != mmclient_dbus_encode_hdr(&args, hdr))
  {
    MMCLIENT_LOG_ERR("%s(): failed to encode header!\n", __func__);
    goto bail;
  }

  /* Encode message */
  if (MM_FAILURE == mmclient_dbus_encode_msg(hdr, enc_type, msg, &args, data, &error))
  {
    MMCLIENT_LOG_ERR("%s(): failed to encode message!\n", __func__);
    goto bail;
  }

  if (!dbus_connection_send(conn, msg, NULL))
  {
    MMCLIENT_LOG_ERR("%s(): failed to send reply message!", __func__);
    goto bail;
  }

  /* Push the message onto the bus */
  dbus_connection_flush(conn);

  rc = MM_SUCCESS;

bail:
  dbus_error_free(&error);
  return rc;
}

/*=================================================================================
  FUNCTION: mmclient_dbus_send_msg_sync
=================================================================================*/
/*!
@brief
  Send synchronous message via DBus
*/
/*===============================================================================*/
int mmclient_dbus_send_msg_sync
(
  DBusConnection      *conn,
  DBusMessage         *msg,
  mmclient_msg_hdr_t  *hdr,
  void                *req_data,
  void                *resp_data
)
{
  int                rc = MM_FAILURE;
  mmclient_msg_hdr_t *resp_hdr;
  DBusMessageIter    req_iter;
  DBusMessageIter    resp_iter;
  DBusMessage        *reply_msg;
  DBusError          err;

  if (!conn && !hdr && !msg)
  {
    MMCLIENT_LOG_ERR("%s(): invalid input params!\n", __func__);
    return rc;
  }

  dbus_error_init(&err);

  /* Prepare request message arguments */

  /* Prepare the header */
  dbus_message_iter_init_append(msg, &req_iter);
  if (MM_SUCCESS != mmclient_dbus_encode_hdr(&req_iter, hdr))
  {
    MMCLIENT_LOG_ERR("%s(): failed to encode header!\n", __func__);
    goto bail;
  }

  /* Encode message */
  if (MM_SUCCESS != mmclient_dbus_encode_msg(hdr, TYPE_ENCODE, msg, &req_iter, req_data, &err))
  {
    MMCLIENT_LOG_ERR("%s(): failed to encode message!\n", __func__);
    goto bail;
  }

  /* Send the message and wait for reply, default timeout is 5 secs */
  reply_msg = dbus_connection_send_with_reply_and_block(conn, msg, MMCLIENT_DBUS_DEFAULT_TIMEOUT,
                                                        &err);
  if (dbus_error_is_set(&err))
  {
    MMCLIENT_LOG_ERR("%s(): Failed to send message!\nName: %s Err: %s\n",
                     __func__, err.name, err.message);
    goto bail;
  }

  /* Release the reference to the request message object */
  dbus_message_unref(msg);

  /* Decode the header */
  MMCLIENT_LOG_LOW("%s(): received response...decoding message\n", __func__);
  dbus_message_iter_init(reply_msg, &resp_iter);
  resp_hdr = mmclient_dbus_decode_hdr(reply_msg, &resp_iter);
  if (!resp_hdr)
  {
    MMCLIENT_LOG_ERR("%s(): failed to decode error!\n", __func__);
    goto bail;
  }

  /* Save the client ID returned from DBus locally in case its set to the default value.
     Since each client has its own copy of the messaging library the client_id will be
     unique per client*/
  if (MMCLIENT_INVALID_CLIENT_ID == client_id)
  {
    client_id = resp_hdr->client_id;
  }

  /* Decode the response message and return it as part of the resp_data pointer */
  if (MM_SUCCESS != mmclient_dbus_decode_msg(resp_hdr, TYPE_DECODE, reply_msg, &resp_iter,
                                           resp_data, &err))
  {
    MMCLIENT_LOG_ERR("%s(): msg decoding failed!\n", __func__);
    goto bail;
  }

  /* Unreference the reply message after we have completed the decoding */
  dbus_message_unref(reply_msg);
  mmclient_free_msg_hdr(resp_hdr);

  rc = MM_SUCCESS;

bail:
  dbus_error_free(&err);
  return rc;
}

/*=================================================================================
  FUNCTION: mmclient_dbus_send_signal
=================================================================================*/
/*!
@brief
  Send signal/indication/unsolicited messages via DBus
*/
/*===============================================================================*/
int mmclient_dbus_send_signal
(
  DBusConnection     *conn,
  DBusMessage        *msg,
  mmclient_msg_hdr_t *hdr,
  void               *data
)
{
  int rc = MM_FAILURE;
  DBusError error;
  DBusMessageIter sig_iter;

  if (!hdr || !data || !msg)
  {
    MMCLIENT_LOG_ERR("%s(): invalid input params!\n", __func__);
    return rc;
  }

  dbus_error_init(&error);

  dbus_message_iter_init_append(msg, &sig_iter);
  if (MM_SUCCESS != mmclient_dbus_encode_hdr(&sig_iter, hdr))
  {
    MMCLIENT_LOG_ERR("%s(): failed to encode header!\n", __func__);
    goto bail;
  }

  /* Encode message
     The encoding format for signals will be
     Msg HDR + Service Handle + CB information */
  if (MM_SUCCESS != mmclient_dbus_encode_msg(hdr, TYPE_ENCODE, msg, &sig_iter, data, &error))
  {
    MMCLIENT_LOG_ERR("%s(): failed to encode message!\n", __func__);
    goto bail;
  }

  if (!dbus_connection_send(conn, msg, NULL))
  {
    MMCLIENT_LOG_ERR("%s(): failed to send reply message!", __func__);
    goto bail;
  }

  /* Push the message onto the bus */
  dbus_connection_flush(conn);

  rc = MM_SUCCESS;

bail:
  dbus_error_free(&error);
  return rc;
}

#endif /* FEATURE_DATAOSS_TARGET_MCTM */
