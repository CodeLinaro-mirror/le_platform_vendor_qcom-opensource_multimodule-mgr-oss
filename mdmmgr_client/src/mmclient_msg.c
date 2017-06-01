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
  { MSG_ID_DATA_GET_CALL_INFO_REQ,        METHOD_DATA_GET_CALL_INFO },
  { MSG_ID_DATA_GET_CALL_END_REASON_REQ,  METHOD_DATA_GET_CALL_END_REASON },
  { MSG_ID_DATA_CALL_INFO_IND,            SIGNAL_DATA_CALL_INFO_IND},
  { MSG_ID_PROFILE_QUERY_REQ,             METHOD_PROFILE_QUERY},
  { MSG_ID_PROFILE_CREATE_REQ,            METHOD_PROFILE_CREATE},
  { MSG_ID_PROFILE_DELETE_REQ,            METHOD_PROFILE_DELETE},
  { MSG_ID_PROFILE_MODIFY_REQ,            METHOD_PROFILE_MODIFY},
  { MSG_ID_NW_REG_GET_SRVC_HNDL_REQ,      METHOD_NW_REG_GET_SRVC_HNDL },
  { MSG_ID_NW_REG_RELEASE_SRVC_HNDL_REQ,  METHOD_NW_REG_RELEASE_SRVC_HNDL },
  { MSG_ID_NW_REG_GET_PROPERTIES_REQ,     METHOD_NW_REG_GET_PROPERTIES },
  { MSG_ID_NW_REG_REGISTER_NETWORK_REQ,   METHOD_NW_REG_REGISTER_NETWORK },
  { MSG_ID_NW_REG_GET_OPERATOR_REQ,       METHOD_NW_REG_GET_OPERATOR },
  { MSG_ID_NW_REG_SCAN_OPERATORS_REQ,     METHOD_NW_REG_SCAN_OPERATORS },
  { MSG_ID_NW_REG_GET_RADIO_SETTINGS_REQ, METHOD_NW_REG_GET_RADIO_SETTINGS },
  { MSG_ID_NW_REG_SET_RADIO_SETTINGS_REQ, METHOD_NW_REG_SET_RADIO_SETTINGS },
  { MSG_ID_NW_REG_REGISTER_IND_REQ,       METHOD_NW_REG_PROPERTIES_REGISTER_IND },
  { MSG_ID_NW_REG_PROPERTIES_IND,         SIGNAL_NW_REG_PROPERTIES_IND },
  { MSG_ID_NW_REG_SCAN_OPERATORS_IND,     SIGNAL_NW_REG_SCAN_OPERATORS_IND },
  { MSG_ID_SIM_GET_SRVC_HNDL_REQ,         METHOD_SIM_GET_SRVC_HNDL },
  { MSG_ID_SIM_RELEASE_SRVC_HNDL_REQ,     METHOD_SIM_RELEASE_SRVC_HNDL },
  { MSG_ID_SIM_ENTER_PIN_REQ,             METHOD_SIM_ENTER_PIN },
  { MSG_ID_SIM_CHANGE_PIN_REQ,            METHOD_SIM_CHANGE_PIN },
  { MSG_ID_SIM_RESET_PIN_REQ,             METHOD_SIM_RESET_PIN },
  { MSG_ID_SIM_SET_PIN_PROTECTION_REQ,    METHOD_SIM_SET_PIN_PROTECTION },
  { MSG_ID_SIM_GET_PROPERTIES_REQ,        METHOD_SIM_GET_PROPERTIES },
  { MSG_ID_SIM_REGISTER_IND_REQ,          METHOD_SIM_REGISTER_IND },
  { MSG_ID_SIM_READ_RECORD_REQ,           METHOD_SIM_READ_RECORD },
  { MSG_ID_SIM_READ_TRANSPARENT_REQ,      METHOD_SIM_READ_TRANSPARENT },
  { MSG_ID_SIM_GET_FILE_ATTRIBUTES_REQ,   METHOD_SIM_GET_FILE_ATTRIBUTES },
  { MSG_ID_SIM_AVAILABILITY_IND,          SIGNAL_SIM_AVAILABILITY_IND },
  { MSG_ID_SIM_PROPERTIES_IND,            SIGNAL_SIM_PROPERTIES_IND },
  { MSG_ID_ATTACH_GET_STATUS_REQ,         METHOD_ATTACH_GET_STATUS },
  { MSG_ID_ATTACH_SET_ATTACH_REQ,         METHOD_ATTACH_SET_ATTACH },
  { MSG_ID_BANDWIDTH_IND_REG_REQ,         METHOD_BW_IND_REG},
  { MSG_ID_BANDWIDTH_QUERY_REQ,           METHOD_BW_QUERY},
  { MSG_ID_BANDWIDTH_THROUGHPUT_IND,      SIGNAL_BW_IND},
  { MSG_ID_MDMMGR_CLIENT_DISCONNECT,      METHOD_MDMMGR_CLIENT_DISCONNECT }
};

#define MAX_MSGS (sizeof(mmclient_msg_tbl) / sizeof(mmclient_msg_tbl[0]))

/*============================================================================
  FUNCTION: mmclient_dbus_struct_parse
============================================================================*/
/*!
@brief
  Check whether passed dbus_type is matching to the one encoded
*/
/*==========================================================================*/
static int mmclient_dbus_struct_parse(int dbus_type, DBusMessageIter **iter, void *ptr)
{
   if(dbus_type == dbus_message_iter_get_arg_type(*iter))
   {
     dbus_message_iter_get_basic(*iter, ptr);
     dbus_message_iter_next(*iter);
     MMCLIENT_LOG_MED("%s() Parsed dbus type %d \n",__func__, dbus_type);
   }
   else
   {
     MMCLIENT_LOG_ERR("%s() Expected %d and Received %d type did not match \n",
                      __func__, dbus_type, dbus_message_iter_get_arg_type(*iter));
     return MMCLIENT_FAILURE;
   }

   return MMCLIENT_SUCCESS;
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

  /* After confirming the main argument type to be that of DBUS_TYPE_ARRAY
     we need to see whether the internal element type is indeed
     of DBUS_TYPE_BYTE */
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
  char *nad_hndl = NULL;
  char *client_dbus_name = NULL;
  unsigned char *msg_data;  /* Used to encode and decode messages as bytes */
  uint32_t num_nads;
  mmclient_nad_inst_t nad_inst;
  mmclient_nad_status_t nad_status;
  mmclient_status_t nad_rel_status;
  nad_cb_info_t nad_ind;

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
      /* Encode the client dbus name to the message for server side bookeeping */
      if (TYPE_ENCODE == enc_type)
      {
        client_dbus_name = (char*) data;
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &client_dbus_name))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }
      } /* encode */
      else
      {
        if (DBUS_TYPE_STRING == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &client_dbus_name);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        strncpy(((char *) data), client_dbus_name, MMCLIENT_MAX_DBUS_NAME_LEN);
      } /* decode */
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
          MMCLIENT_LOG_ERR("%s(): failed to encode response message for NAD service msg_id [%d]!\n",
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
  int rc = MM_FAILURE, j;
  uint32_t i;
  unsigned char  *nad_hndl = NULL;
  unsigned char   *data_hndl = NULL;
  uint16_t start_data_resp = MM_FAILURE;
  uint16_t stop_data_resp  = MM_FAILURE;
  mmclient_data_call_param_info_ptr_t  data_call_params;
  mmclient_data_call_param_info_t      call_params_str;
  mmclient_call_info_formatter_ptr_t   data_info;
  mmclient_call_info_formatter_t       data_info_params;
  mmclient_netmgr_cb_cmd_t             data_cb;
  mmclient_call_info_param_info_t      data_cb_struct;
  mmclient_call_end_reason_t           ce;
  mmclient_data_bearer_tech_t          bt;
  DBusMessageIter iter_struct;
  DBusMessageIter *iter_struct_ptr = NULL;

  memset(&data_call_params, 0, sizeof(data_call_params));
  memset(&call_params_str, 0, sizeof(call_params_str));
  memset(&data_info, 0, sizeof(data_info));
  memset(&data_info_params, 0, sizeof(data_info_params));
  memset(&data_cb, 0, sizeof(data_cb));
  memset(&data_cb_struct, 0, sizeof(data_cb_struct));
  memset(&ce, 0, sizeof(ce));

  if (MSG_ID_INVALID == msg_id || !args || !data)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!\n", __func__);
    goto bail;
  }

  switch (msg_id)
  {
  case MSG_ID_DATA_GET_SRVC_HNDL_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        nad_hndl = (unsigned char*) data;
        MMCLIENT_LOG_MED("%s(): Requesting Data hndl for NAD handle: %s\n", __func__, nad_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nad_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

      }
      else if(TYPE_DECODE == enc_type)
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

        strncpy((char *) data, (char *)nad_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
        MMCLIENT_LOG_MED("%s(): NAD handle copied locally (data): %s\n", __func__, (unsigned char*) data);
      }
    }

    break; /* case MSG_ID_DATA_GET_SRVC_HNDL_REQ */

  case MSG_ID_DATA_GET_SRVC_HNDL_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        data_hndl = (unsigned char*) data;
        MMCLIENT_LOG_MED("%s(): Sending Data hndl for NAD handle: %s\n", __func__, data_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &data_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &data_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        strncpy(((char *) data), (char *)data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
        MMCLIENT_LOG_MED("%s(): Data handle returned from server: %s\n", __func__, (unsigned char*)data_hndl);
      }

    }

    break; /* case MSG_ID_DATA_GET_SRVC_HNDL_RESP */

  case MSG_ID_DATA_START_CALL_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        data_call_params = *((mmclient_data_call_param_info_ptr_t*) data);

        /* open the struct for appending*/
        if(!dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct))
        {
          MMCLIENT_LOG_ERR("%s(): failed to open container srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*Data Handle*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_call_params.data_hndl)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Data handle for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IP family*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &(data_call_params.ip_family)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Ip family for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

         /*Tech pref*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &(data_call_params.tech_pref)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode tech pref for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*auth pref*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &(data_call_params.auth_pref)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode auth pref for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*apn name*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING, &(data_call_params.apn_name)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode apn name for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*user name*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING, &(data_call_params.user_name)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode user name for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*password*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING, &(data_call_params.password)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode password for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /* close the struct container*/
        dbus_message_iter_close_container(args, &iter_struct);
      }
      else if(TYPE_DECODE == enc_type)
      {
         if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(args))
         {
           dbus_message_iter_recurse(args, &iter_struct);

           iter_struct_ptr = &iter_struct;

           if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_call_params.data_hndl)))
           {
             if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_INT32, &iter_struct_ptr, (void*)&(data_call_params.ip_family)))
             {
               if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_INT32, &iter_struct_ptr, (void*)&(data_call_params.tech_pref)))
               {
                 if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_INT32, &iter_struct_ptr, (void*)&(data_call_params.auth_pref)))
                 {
                   if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_call_params.apn_name)))
                   {
                     if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_call_params.user_name)))
                     {
                       if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_call_params.password)))
                       {
                         /* There should be no more data after this in the iterator */
                         if (dbus_message_iter_has_next(iter_struct_ptr))
                         {
                            MMCLIENT_LOG_ERR("%s(): unexpected message in the iterator!\n", __func__);
                            goto bail;
                         }
                       }
                     }
                   }
                 }
               }
             }
           }
         }
         else
         {
           MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
           goto bail;
         }

         strncpy((char *)call_params_str.data_hndl, (char *)data_call_params.data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
         call_params_str.call_params.ip_family = (data_call_params.ip_family);
         call_params_str.call_params.tech_pref = (data_call_params.tech_pref);
         call_params_str.call_params.auth_pref = (data_call_params.auth_pref);
         strncpy((char *)call_params_str.call_params.apn_name, (char *)data_call_params.apn_name, MMCLIENT_MAX_APN_LEN);
         strncpy((char *)call_params_str.call_params.user_name, (char *)data_call_params.user_name, MMCLIENT_MAX_USERNAME_LEN);
         strncpy((char *)call_params_str.call_params.password, (char *)data_call_params.password, MMCLIENT_MAX_PASSWORD_LEN);

         MMCLIENT_LOG_ERR("%s(): DECODED DATA HANDLE %s ! \n", __func__, call_params_str.data_hndl);
         MMCLIENT_LOG_ERR("%s(): DECODED IP family   %d ! \n", __func__, call_params_str.call_params.ip_family);
         MMCLIENT_LOG_ERR("%s(): DECODED tech pref   %d ! \n", __func__, call_params_str.call_params.tech_pref);
         MMCLIENT_LOG_ERR("%s(): DECODED auth pred   %d ! \n", __func__, call_params_str.call_params.auth_pref);
         MMCLIENT_LOG_ERR("%s(): DECODED APN name    %s ! \n", __func__, call_params_str.call_params.apn_name);
         MMCLIENT_LOG_ERR("%s(): DECODED user name   %s ! \n", __func__, call_params_str.call_params.user_name);
         MMCLIENT_LOG_ERR("%s(): DECODED password    %s ! \n", __func__, call_params_str.call_params.password);

         /* Copy the content locally */
         *((mmclient_data_call_param_info_t*)data) = call_params_str;
      }

    }

    break; /* case MSG_ID_DATA_START_CALL_REQ */

  case MSG_ID_DATA_START_CALL_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        start_data_resp = *((uint16_t*) data);
        MMCLIENT_LOG_MED("%s(): Sending Start Data response : %s\n", __func__,
                                                               (start_data_resp == MM_SUCCESS)? "Success":"Failure");
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT16, &start_data_resp))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_UINT16 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &start_data_resp);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Start data call response: %d\n", __func__, start_data_resp);
        *( (int*) data ) = start_data_resp;
      }

    }

    break; /* case MSG_ID_DATA_START_CALL_RESP */

  case MSG_ID_DATA_STOP_CALL_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        data_hndl = (unsigned char*)data;
        MMCLIENT_LOG_MED("%s(): Stopping Data call on Data hndl %s\n", __func__, data_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &data_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &data_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Data handle to stop data call on: %s\n", __func__, data_hndl);
        strncpy((( char *) data), (char *)data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
      }

    }

    break; /* case MSG_ID_DATA_STOP_CALL_REQ */

  case MSG_ID_DATA_STOP_CALL_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        stop_data_resp = *((uint16_t*) data);
        MMCLIENT_LOG_MED("%s(): Sending Stop data call response handle: %s\n", __func__,
                                                                          (stop_data_resp == MM_SUCCESS)? "Success":"Failure");
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT16, &stop_data_resp))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_UINT16 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &stop_data_resp);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Stop data call response: %d\n", __func__, stop_data_resp);
        *( (int*) data ) = stop_data_resp;
      }

    }

    break; /* case MSG_ID_DATA_STOP_CALL_RESP */

  case MSG_ID_DATA_RELEASE_SRVC_HNDL_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        data_hndl = (unsigned char*)data;
        MMCLIENT_LOG_MED("%s(): Releasing Data hndl %s\n", __func__, data_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &data_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &data_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Data handle to be released from server: %s\n", __func__, data_hndl);
        strncpy((( char *) data), (char *)data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
      }

    }

    break; /* case MSG_ID_DATA_RELEASE_SRVC_HNDL_REQ */

  case MSG_ID_DATA_RELEASE_SRVC_HNDL_RESP:
    {

    }

    break; /* case MSG_ID_DATA_RELEASE_SRVC_HNDL_RESP */

  case MSG_ID_DATA_GET_CALL_END_REASON_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        data_hndl = (unsigned char*)data;
        MMCLIENT_LOG_MED("%s(): Getting call end reason on Data hndl %s\n", __func__, data_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &data_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &data_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Data handle to query call end reason on: %s\n", __func__, data_hndl);
        strncpy(((char *) data), (char *)data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
      }

    }

    break; /* case MSG_ID_DATA_GET_CALL_END_REASON_REQ */

  case MSG_ID_DATA_GET_CALL_END_REASON_RESP:
  {
     if(TYPE_ENCODE == enc_type)
     {
        ce = *((mmclient_call_end_reason_t*) data);

        /* open the struct for appending*/
        if(!dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct))
        {
          MMCLIENT_LOG_ERR("%s(): failed to open container srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IP family*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(ce.ip_family)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Ip family for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 type*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32, &(ce.ip4.type)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Ip family for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

         /*IPv4 code*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32, &(ce.ip4.code)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode tech pref for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 type*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32, &(ce.ip6.type)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode auth pref for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 code*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32, &(ce.ip6.code)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode apn name for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /* close the struct container*/
        dbus_message_iter_close_container(args, &iter_struct);
      }
      else if(TYPE_DECODE == enc_type)
      {
         if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(args))
         {
           dbus_message_iter_recurse(args, &iter_struct);

           iter_struct_ptr = &iter_struct;

           if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(ce.ip_family)))
           {
             if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(ce.ip4.type)))
             {
               if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(ce.ip4.code)))
               {
                 if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(ce.ip6.type)))
                 {
                   if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(ce.ip6.code)))
                   {
                     /* There should be no more data after this in the iterator */
                     if (dbus_message_iter_has_next(&iter_struct))
                     {
                       MMCLIENT_LOG_ERR("%s(): unexpected message in the iterator!\n", __func__);
                       goto bail;
                     }
                   }
                 }
               }
             }
           }

         }
         else
         {
           MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
           goto bail;
         }

         /* Copy the content locally */
         *((mmclient_call_end_reason_t*)data) = ce;
      }
  }

    break;

  case MSG_ID_DATA_GET_CALL_INFO_REQ:
  {
      if (TYPE_ENCODE == enc_type)
      {
        data_hndl = (unsigned char*)data;
        MMCLIENT_LOG_MED("%s(): Querying call info on Data hndl %s\n", __func__, data_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &data_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &data_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Data handle to query info on on: %s\n", __func__, data_hndl);
        strncpy(((char *) data), (char *)data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
      }

    }

    break; /* case MSG_ID_DATA_RELEASE_SRVC_HNDL_RESP */

  case MSG_ID_DATA_GET_CALL_INFO_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
         data_info = *((mmclient_call_info_formatter_ptr_t*) data);

         MMCLIENT_LOG_MED("%s(): Sending Call info indication: \n", __func__);

         /* open the struct for appending*/
         if(!dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct))
         {
            MMCLIENT_LOG_ERR("%s(): failed to open container srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_DATA_CALL, msg_id);
            goto bail;
         }

         /*IFACE_name*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.iface)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Iface name for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*num_addrs*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.num_addrs)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode num addrs for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*Valid V4*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.valid_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Valid V4 for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*Valid V6*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.valid_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Valid V6 for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IP v4 type*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.ip_type_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IP v4 type for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 address*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.iface_addr_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv4 address for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 mask*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.iface_mask_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv4 mask for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 gateway*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.gtwy_addr_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv4 gateway for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 gtway mask*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.gtwy_mask_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv4 gtway mask for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 DNS primary*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.dnsp_addr_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv4 DNS primary for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv4 DNS secondary*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.dnss_addr_v4)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv4 DNS secondary for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }


        /*IP v6 type*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.ip_type_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IP v6 type for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 address*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.iface_addr_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv6 address for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 mask*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.iface_mask_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv6 mask for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 gateway*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.gtwy_addr_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv6 gateway for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 gtway mask*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_info.gtwy_mask_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv6 gtway mask for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 DNS primary*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.dnsp_addr_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv6 DNS primary for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*IPv6 DNS secondary*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_info.dnss_addr_v6)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode IPv6 DNS secondary for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /* close the struct container*/
        dbus_message_iter_close_container(args, &iter_struct);

      }
      else if(TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_recurse(args, &iter_struct);

          iter_struct_ptr = &iter_struct;

          if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.iface)))
          {
            if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.num_addrs)))
            {
              if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.valid_v4)))
              {
                if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.valid_v6)))
                {
                  if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.ip_type_v4)))
                  {
                    if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.iface_addr_v4)))
                    {
                      if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.iface_mask_v4)))
                      {
                        if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.gtwy_addr_v4)))
                        {
                          if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.gtwy_mask_v4)))
                          {
                            if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.dnsp_addr_v4)))
                            {
                              if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.dnss_addr_v4)))
                              {
                                if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.ip_type_v6)))
                                {
                                  if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.iface_addr_v6)))
                                  {
                                    if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.iface_mask_v6)))
                                    {
                                      if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.gtwy_addr_v6)))
                                      {
                                        if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_UINT32, &iter_struct_ptr, (void*)&(data_info.gtwy_mask_v6)))
                                        {
                                          if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.dnsp_addr_v6)))
                                          {
                                            if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_info.dnss_addr_v6)))
                                            {
                                               /* There should be no more data after this in the iterator */
                                               if (dbus_message_iter_has_next(&iter_struct))
                                               {
                                                  MMCLIENT_LOG_ERR("%s(): unexpected message in the iterator!", __func__);
                                                  goto bail;
                                               }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }

       } /* Read cb struct */


       strncpy((char *)data_info_params.iface, (char *)data_info.iface, MMCLIENT_MAX_IFACE_NAME_LEN+1);
       data_info_params.num_addrs                = data_info.num_addrs;
       data_info_params.valid_v4                 = data_info.valid_v4;
       data_info_params.valid_v6                 = data_info.valid_v6;

       data_info_params.ip_type_v4               = data_info.ip_type_v4;
       strncpy((char *)data_info_params.iface_addr_v4, (char *)data_info.iface_addr_v4, MMCLIENT_STR_V4_BUF_SIZE);
       data_info_params.iface_mask_v4            = data_info.iface_mask_v4;
       strncpy((char *)data_info_params.gtwy_addr_v4, (char *)data_info.gtwy_addr_v4, MMCLIENT_STR_V4_BUF_SIZE);
       data_info_params.gtwy_mask_v4             = data_info.gtwy_mask_v4;
       strncpy((char *)data_info_params.dnsp_addr_v4, (char *)data_info.dnsp_addr_v4, MMCLIENT_STR_V4_BUF_SIZE);
       strncpy((char *)data_info_params.dnss_addr_v4, (char *)data_info.dnss_addr_v4, MMCLIENT_STR_V4_BUF_SIZE);

       data_info_params.ip_type_v6               = data_info.ip_type_v6;
       strncpy((char *)data_info_params.iface_addr_v6, (char *)data_info.iface_addr_v6, MMCLIENT_STR_V6_BUF_SIZE);
       data_info_params.iface_mask_v6            = data_info.iface_mask_v6;
       strncpy((char *)data_info_params.gtwy_addr_v6, (char *)data_info.gtwy_addr_v6, MMCLIENT_STR_V6_BUF_SIZE);
       data_info_params.gtwy_mask_v6             = data_info.gtwy_mask_v6;
       strncpy((char *)data_info_params.dnsp_addr_v6, (char *)data_info.dnsp_addr_v6, MMCLIENT_STR_V6_BUF_SIZE);
       strncpy((char *)data_info_params.dnss_addr_v6, (char *)data_info.dnss_addr_v6, MMCLIENT_STR_V6_BUF_SIZE);

        /* Copy the content locally */
         *( (mmclient_call_info_formatter_t*) data) = data_info_params;
       } /* Type decode*/


    }

    break; /* case MSG_ID_DATA_GET_CALL_INFO_RESP */

  case MSG_ID_DATA_CALL_INFO_IND:
    {
      if (TYPE_ENCODE == enc_type)
      {
         data_cb = *((mmclient_netmgr_cb_cmd_t*)data);
        /* open the struct for appending*/
        if(!dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct))
        {
          MMCLIENT_LOG_ERR("%s(): failed to open container srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*Call event*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32 , &(data_cb.call_evt)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Data handle for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /*Data Handle*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_cb.data_hndl)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Data handle for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }

        /* close the struct container*/
        dbus_message_iter_close_container(args, &iter_struct);

      }
      else if(TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(args))
        {
           dbus_message_iter_recurse(args, &iter_struct);

           if((DBUS_TYPE_UINT32  == dbus_message_iter_get_arg_type(&iter_struct)))
           {
             dbus_message_iter_get_basic(&iter_struct, &(data_cb.call_evt));
             dbus_message_iter_next(&iter_struct);

             if((DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(&iter_struct)))
             {
               dbus_message_iter_get_basic(&iter_struct, &(data_cb.data_hndl));
               dbus_message_iter_next(&iter_struct);

               /* There should be no more data after this in the iterator */
               if (dbus_message_iter_has_next(&iter_struct))
               {
                 MMCLIENT_LOG_ERR("%s(): unexpected message in the iterator!", __func__);
                 goto bail;
               }
             }
           }
         }

         data_cb_struct.evt = data_cb.call_evt;
         strncpy((char *)data_cb_struct.data_hndl, (char *)data_cb.data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);

         *((mmclient_call_info_param_info_t*)data) = data_cb_struct;

       }
    }

    break; /* case MSG_ID_DATA_CALL_INFO_IND */

  case MSG_ID_DATA_GET_CURR_BEARER_TECH_REQ:
  {
      if (TYPE_ENCODE == enc_type)
      {
        data_hndl = (unsigned char*)data;
        MMCLIENT_LOG_MED("%s(): Querying Bearer tech on Data hndl %s\n", __func__, data_hndl);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &data_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_DATA_CALL, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &data_hndl);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): Data handle to query Bearer tech on: %s\n", __func__, data_hndl);
        strncpy(((char *) data), (char *)data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
      }
  }

    break; /* case MSG_ID_DATA_GET_CURR_BEARER_TECH_REQ */

  case MSG_ID_DATA_GET_CURR_BEARER_TECH_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        /* Encode the response for the MSG_ID_NAD_GET_NUM_NAD_INSTANCES message */
        bt = *((uint32_t*) data);
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT32, &bt))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response message for BT query [%d]!",
                         __func__, MSG_ID_DATA_GET_CURR_BEARER_TECH_RESP);
          goto bail;
        }
      } /* encode */
      else if (TYPE_DECODE == enc_type)
      {
        /* Decode the response for the MSG_ID_NAD_GET_NUM_NAD_INSTANCES message */
        if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &bt);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected error!\n", __func__);
          goto bail;
        }

        /* Copy the response into the structure passed by client */
        *( (uint32_t*) data ) = bt;
      } /* decode */
    }

    break; /* case MSG_ID_DATA_GET_CURR_BEARER_TECH_RESP */

  } /* switch (msg_id) */

  rc = MM_SUCCESS;

bail:
  return rc;
}

/*============================================================================
  FUNCTION: mmclient_process_profile_srvc_msgs
============================================================================*/
/*!
@brief
  Helper function to process profile service related messages
*/
/*==========================================================================*/
static int mmclient_process_profile_srvc_msgs
(
  mmclient_msg_id_t     msg_id,
  mmclient_enc_type_t   enc_type,
  DBusMessageIter    *args,
  void               *data
)
{
  int rc = MM_FAILURE;
  uint32_t reti = MM_FAILURE;
  unsigned char  *nad_hndl = NULL;
  DBusMessageIter iter_struct;
  DBusMessageIter *iter_struct_ptr = NULL;
  mmclient_data_call_param_info_ptr_t  data_profile_params;
  mmclient_data_call_param_info_t      profile_params_str;
  uint32_t                             prof_num;
  mmclient_profile_delete_info_t       profile_delete_params;
  mmclient_prof_param_t                profile_params;

  memset(&data_profile_params , 0, sizeof(data_profile_params));
  memset(&profile_params_str , 0, sizeof(profile_params_str));
  memset(&profile_delete_params , 0, sizeof(profile_delete_params));

  if (MSG_ID_INVALID == msg_id || !args || !data)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!", __func__);
    goto bail;
  }

  switch (msg_id)
  {
    case MSG_ID_PROFILE_QUERY_REQ:
    case MSG_ID_PROFILE_CREATE_REQ:
    {

      if (TYPE_ENCODE == enc_type)
      {
        data_profile_params = *((mmclient_data_call_param_info_ptr_t*) data);

        /* open the struct for appending*/
        if(!dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct))
        {
          MMCLIENT_LOG_ERR("%s(): failed to open container srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /*NAD Handle*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING , &(data_profile_params.data_hndl)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode NAD handle for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /*IP family*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &(data_profile_params.ip_family)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode Ip family for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

         /*Tech pref*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &(data_profile_params.tech_pref)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode tech pref for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /*auth pref*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_INT32, &(data_profile_params.auth_pref)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode auth pref for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /*apn name*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING, &(data_profile_params.apn_name)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode apn name for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /*user name*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING, &(data_profile_params.user_name)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode user name for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /*password*/
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING, &(data_profile_params.password)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode password for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /* close the struct container*/
        dbus_message_iter_close_container(args, &iter_struct);
      }
      else if(TYPE_DECODE == enc_type)
      {
         if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(args))
         {
           dbus_message_iter_recurse(args, &iter_struct);

           iter_struct_ptr = &iter_struct;

           if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_profile_params.data_hndl)))
           {
             if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_INT32, &iter_struct_ptr, (void*)&(data_profile_params.ip_family)))
             {
               if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_INT32, &iter_struct_ptr, (void*)&(data_profile_params.tech_pref)))
               {
                 if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_INT32, &iter_struct_ptr, (void*)&(data_profile_params.auth_pref)))
                 {
                   if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_profile_params.apn_name)))
                   {
                     if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_profile_params.user_name)))
                     {
                       if(MMCLIENT_SUCCESS == mmclient_dbus_struct_parse(DBUS_TYPE_STRING, &iter_struct_ptr, (void*)&(data_profile_params.password)))
                       {
                         /* There should be no more data after this in the iterator */
                         if (dbus_message_iter_has_next(iter_struct_ptr))
                         {
                            MMCLIENT_LOG_ERR("%s(): unexpected message in the iterator!", __func__);
                            goto bail;
                         }
                       }
                     }
                   }
                 }
               }
             }
           }
         }
         else
         {
           MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
           goto bail;
         }

        strncpy((char *)profile_params_str.data_hndl, (char *)data_profile_params.data_hndl, MMCLIENT_MAX_DATA_HNDL_LEN);
        profile_params_str.call_params.ip_family = (data_profile_params.ip_family);
        profile_params_str.call_params.tech_pref = (data_profile_params.tech_pref);
        profile_params_str.call_params.auth_pref = (data_profile_params.auth_pref);
        strncpy((char *)profile_params_str.call_params.apn_name, (char *)data_profile_params.apn_name, MMCLIENT_MAX_APN_LEN);
        strncpy((char *)profile_params_str.call_params.user_name, (char *)data_profile_params.user_name, MMCLIENT_MAX_USERNAME_LEN);
        strncpy((char *)profile_params_str.call_params.password, (char *)data_profile_params.password, MMCLIENT_MAX_PASSWORD_LEN);

        MMCLIENT_LOG_MED("%s(): msg id %d \n", __func__, msg_id);

        MMCLIENT_LOG_MED("%s(): DECODED NAD HANDLE  %s ! \n", __func__, profile_params_str.data_hndl);
        MMCLIENT_LOG_MED("%s(): DECODED IP family   %d ! \n", __func__, profile_params_str.call_params.ip_family);
        MMCLIENT_LOG_MED("%s(): DECODED tech pref   %d ! \n", __func__, profile_params_str.call_params.tech_pref);
        MMCLIENT_LOG_MED("%s(): DECODED auth pred   %d ! \n", __func__, profile_params_str.call_params.auth_pref);
        MMCLIENT_LOG_MED("%s(): DECODED APN name    %s ! \n", __func__, profile_params_str.call_params.apn_name);
        MMCLIENT_LOG_MED("%s(): DECODED user name   %s ! \n", __func__, profile_params_str.call_params.user_name);
        MMCLIENT_LOG_MED("%s(): DECODED password    %s ! \n", __func__, profile_params_str.call_params.password);

        /* Copy the content locally */
         *((mmclient_data_call_param_info_t*)data) = profile_params_str;
      }

    }
      break; /* MSG_ID_PROFILE_QUERY_REQ / MSG_ID_PROFILE_CREATE_REQ*/

    case MSG_ID_PROFILE_QUERY_RESP:
    case MSG_ID_PROFILE_CREATE_RESP:
    {
        if(TYPE_ENCODE == enc_type)
        {
          prof_num = *((uint32_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT32, &prof_num))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode user name for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_PROFILE, msg_id);
            goto bail;
          }

        }
        else if(TYPE_DECODE ==enc_type)
        {
          /* Decode the response for the MSG_ID_PROFILE_CREATE_RESP message */
          if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &prof_num);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected error!\n", __func__);
            goto bail;
          }

          /* Copy the response into the structure passed by client */
          *( (uint32_t*) data ) = prof_num;
        }
     }
      break; /* MSG_ID_PROFILE_QUERY_RESP / MSG_ID_PROFILE_CREATE_RESP  */

    case MSG_ID_PROFILE_DELETE_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        profile_delete_params = *((mmclient_profile_delete_info_t*) data);

        /* Open struct to encode cb information */
        dbus_message_iter_open_container(args, DBUS_TYPE_STRUCT, NULL, &iter_struct);

        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_STRING,
                                            &profile_delete_params.nad_hndl))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }

        /* Profile num */
        if (!dbus_message_iter_append_basic(&iter_struct, DBUS_TYPE_UINT32,
                                            &profile_delete_params.prof_num))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_NAD, msg_id);
          goto bail;
        }

        dbus_message_iter_close_container(args, &iter_struct);
      }

      if (TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_STRUCT == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_recurse(args, &iter_struct);

          if (DBUS_TYPE_STRING == dbus_message_iter_get_arg_type(&iter_struct))
          {
            /* Read NAD handle information */
            dbus_message_iter_get_basic(&iter_struct, &profile_delete_params.nad_hndl);
            dbus_message_iter_next(&iter_struct);

            /* Read NAD instance */
            if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(&iter_struct))
            {
              dbus_message_iter_get_basic(&iter_struct, &profile_delete_params.prof_num);


              /* There should be no more data after this in the iterator */
              if (dbus_message_iter_has_next(&iter_struct))
              {
                MMCLIENT_LOG_ERR("%s(): unexpected message in the iterator!", __func__);
                goto bail;
              }
            } /* Read Profile num */
          } /* Read NAD handle */
        } /* Read cb struct */

       /* Copy the content locally */
      *( (mmclient_profile_delete_info_t*) data) = profile_delete_params;
      } /* Type decode*/

    }
      break; /* MSG_ID_PROFILE_DELETE_REQ */

    case MSG_ID_PROFILE_DELETE_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        reti = *((uint32_t*) data);
        MMCLIENT_LOG_MED("%s(): Sending profile delete response : %s\n", __func__,
                                                               (reti == MM_SUCCESS)? "Success":"Failure");
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT32, &reti))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &reti);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): profile delete response: %u\n", __func__, reti);
        *( (uint32_t*) data ) = reti;
      }

    }
      break; /* MSG_ID_PROFILE_DELETE_RESP */

    case MSG_ID_PROFILE_SET_INITIAL_ATTACH_REQ:
    case MSG_ID_PROFILE_MODIFY_REQ:
    {
      if(TYPE_ENCODE == enc_type)
      {
        unsigned char buffer[sizeof(mmclient_prof_param_t)];
        unsigned char *msg_data = NULL;
        profile_params = *((mmclient_prof_param_t*) data);
        memcpy(buffer, &profile_params, sizeof(mmclient_prof_param_t));
        msg_data = buffer;

        if(MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                msg_data,
                                                                sizeof(mmclient_prof_param_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
          goto bail;
        }

      } /* TYPE_ENCODE */
      else if(TYPE_DECODE == enc_type)
      {
        unsigned char *msg_payload = NULL;
        if(MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                &msg_payload,
                                                                sizeof(mmclient_prof_param_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
          goto bail;
        }

        profile_params = *((mmclient_prof_param_t *)msg_payload);

        MMCLIENT_LOG_MED("%s() Decoded params Nad handle %s prof num %d \n", __func__,
                                                                profile_params.nad_hndl,
                                                                profile_params.prof_num);
        /* Copy the content locally */
        *((mmclient_prof_param_t*)data) = profile_params;

      } /* TYPE_DECODE */

    }
      break; /* MSG_ID_PROFILE_MODIFY_REQ */

    case MSG_ID_PROFILE_SET_INITIAL_ATTACH_RESP:
    case MSG_ID_PROFILE_MODIFY_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        reti = *((uint32_t*) data);
        MMCLIENT_LOG_MED("%s(): Sending profile modify response : %s\n", __func__,
                                                               (reti == MM_SUCCESS)? "Success":"Failure");
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT32, &reti))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_PROFILE, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        /* DBus low-level library does not provide a good mechanism to send void pointers
        as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
        if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &reti);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): profile modify response: %u\n", __func__, reti);
        *( (uint32_t*) data ) = reti;
      }

    }
      break; /* MSG_ID_PROFILE_MODIFY_RESP */

    default:
      MMCLIENT_LOG_ERR("%s(): Unrecognized msg id %d!", __func__, msg_id);
      goto bail;
      break;
  }

  rc = MM_SUCCESS;

  bail:
    return rc;

}

/*============================================================================
  FUNCTION: mmclient_process_sim_srvc_msgs
============================================================================*/
/*!
@brief
  Helper function to process SIM service related messages
*/
/*==========================================================================*/
static int mmclient_process_sim_srvc_msgs
(
  mmclient_msg_id_t     msg_id,
  mmclient_enc_type_t   enc_type,
  DBusMessageIter       *args,
  void                  *data
)
{
  int rc = MM_FAILURE;
  char *nad_hndl = NULL;
  char *sim_hndl = NULL;
  mmclient_status_t sim_rel_status; /* release sim hndl status*/
  mmclient_status_t sim_reg_status; /* register ind status */
  mmclient_sim_register_ind_t               register_ind_params;
  mmclient_sim_properties_t                 sim_props;
  mmclient_sim_enter_pin_params_t           enter_pin_params;
  mmclient_sim_change_pin_params_t          change_pin_params;
  mmclient_sim_reset_pin_params_t           reset_pin_params;
  mmclient_sim_pin_protection_params_t      pin_protection_params;
  mmclient_sim_read_record_params_t         read_record_params;
  mmclient_sim_record_content_t             record_content;
  mmclient_sim_read_transparent_params_t    read_transparent_params;
  mmclient_sim_transparent_content_t        transparent_content;
  mmclient_sim_get_file_attributes_params_t file_attributes_params;
  mmclient_sim_file_attributes_t            file_attributes;
  mmclient_status_t enter_pin_status;
  mmclient_status_t reset_pin_status;
  mmclient_status_t change_pin_status;
  mmclient_status_t pin_protection_status;
  sim_cb_availability_params_t sim_cb_avail_params;
  sim_cb_properties_params_t sim_cb_props_params;
  /* Todo: use a common buffer */
  unsigned char buffer_reg_ind[sizeof(mmclient_sim_register_ind_t)];
  unsigned char buffer_avail_ind[sizeof(sim_cb_availability_params_t)];
  unsigned char buffer_prop_ind[sizeof(sim_cb_properties_params_t)];
  unsigned char buffer_props[sizeof(mmclient_sim_properties_t)];
  unsigned char buffer_enter_pin[sizeof(mmclient_sim_enter_pin_params_t)];
  unsigned char buffer_change_pin[sizeof(mmclient_sim_change_pin_params_t)];
  unsigned char buffer_reset_pin[sizeof(mmclient_sim_reset_pin_params_t)];
  unsigned char buffer_pin_protection[sizeof(mmclient_sim_pin_protection_params_t)];
  unsigned char buffer_read_record_params[sizeof(mmclient_sim_read_record_params_t)];
  unsigned char buffer_read_transparent_params[sizeof(mmclient_sim_read_transparent_params_t)];
  unsigned char buffer_file_attrib_params[sizeof(mmclient_sim_get_file_attributes_params_t)];
  unsigned char buffer_read_record_content[sizeof(mmclient_sim_record_content_t)];
  unsigned char buffer_read_transparent_content[sizeof(mmclient_sim_transparent_content_t)];
  unsigned char buffer_file_attributes[sizeof(mmclient_sim_file_attributes_t)];

  DBusMessageIter iter_struct;
  DBusMessageIter sub_iter_struct;

  if (MSG_ID_INVALID == msg_id || !args || !data)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!", __func__);
    goto bail;
  }

  switch (msg_id)
  {

    case MSG_ID_SIM_GET_SRVC_HNDL_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nad_hndl = (char*) data;
          MMCLIENT_LOG_MED("%s(): Requesting SIM hndl for NAD handle: %s\n", __func__, nad_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nad_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }

        }
        else if(TYPE_DECODE == enc_type)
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

          strncpy(((char *) data), nad_hndl, MMCLIENT_MAX_SIM_HNDL_LEN);
          MMCLIENT_LOG_MED("%s(): NAD handle copied locally (data): %s\n", __func__, (char*) data);
        }
      }

      break; /* case MSG_ID_SIM_GET_SRVC_HNDL_REQ */

    case MSG_ID_SIM_GET_SRVC_HNDL_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          sim_hndl = (char*) data;
          MMCLIENT_LOG_MED("%s(): Sending SIM hndl for NAD handle: %s\n", __func__, sim_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &sim_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &sim_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          strncpy(((char *) data), sim_hndl, MMCLIENT_MAX_SIM_HNDL_LEN);
          MMCLIENT_LOG_MED("%s(): SIM handle returned from server: %s\n", __func__, (char*)sim_hndl);
        }

      }

      break; /* case MSG_ID_SIM_GET_SRVC_HNDL_RESP */

    case MSG_ID_SIM_RELEASE_SRVC_HNDL_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          sim_hndl = (char*)data;
          MMCLIENT_LOG_MED("%s(): Releasing SIM hndl %s\n", __func__, sim_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &sim_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &sim_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          MMCLIENT_LOG_MED("%s(): SIM handle to be released from server: %s\n", __func__, sim_hndl);
          strncpy(((char *) data), sim_hndl, MMCLIENT_MAX_SIM_HNDL_LEN);
        }
      }

      break; /* case MSG_ID_SIM_RELEASE_SRVC_HNDL_REQ */

    case MSG_ID_SIM_RELEASE_SRVC_HNDL_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          sim_rel_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &sim_rel_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        }

        if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &sim_rel_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = sim_rel_status;
        }
      }

      break; /* case MSG_ID_SIM_RELEASE_SRVC_HNDL_RESP */

    case MSG_ID_SIM_ENTER_PIN_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_enter_pin, data, sizeof(mmclient_sim_enter_pin_params_t));
          msg_data = buffer_enter_pin;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_enter_pin_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_enter_pin_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          enter_pin_params = *((mmclient_sim_enter_pin_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s pin=%s pin_len=%d pin_type=%d",
                           __func__,
                           enter_pin_params.sim_hndl,
                           enter_pin_params.enter_pin_info.pin,
                           enter_pin_params.enter_pin_info.pin_len,
                           enter_pin_params.enter_pin_info.type);

          /* Copy the content locally */
          *( (mmclient_sim_enter_pin_params_t*) data ) = enter_pin_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_ENTER_PIN_REQ */

    case MSG_ID_SIM_ENTER_PIN_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          enter_pin_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &enter_pin_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        } /* Type encode*/

        if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &enter_pin_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = enter_pin_status;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_ENTER_PIN_RESP */

    case MSG_ID_SIM_CHANGE_PIN_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_change_pin, data, sizeof(mmclient_sim_change_pin_params_t));
          msg_data = buffer_change_pin;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_change_pin_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_change_pin_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          change_pin_params = *((mmclient_sim_change_pin_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s old_pin=%s old_pin_len=%d "
                           "new_pin=%s new_pin_len=%d pin_type=%d", __func__,
                           change_pin_params.sim_hndl,
                           change_pin_params.change_pin_info.old_pin,
                           change_pin_params.change_pin_info.old_pin_len,
                           change_pin_params.change_pin_info.new_pin,
                           change_pin_params.change_pin_info.new_pin_len,
                           change_pin_params.change_pin_info.type);

          /* Copy the content locally */
          *( (mmclient_sim_change_pin_params_t*) data ) = change_pin_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_CHANGE_PIN_REQ */

    case MSG_ID_SIM_CHANGE_PIN_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          change_pin_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &change_pin_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        } /* Type encode*/

        if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &change_pin_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = change_pin_status;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_CHANGE_PIN_RESP */

    case MSG_ID_SIM_RESET_PIN_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_reset_pin, data, sizeof(mmclient_sim_reset_pin_params_t));
          msg_data = buffer_reset_pin;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_reset_pin_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_reset_pin_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          reset_pin_params = *((mmclient_sim_reset_pin_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s puk=%s puk_len=%d "
                           "new_pin=%s new_pin_len=%d pin_type=%d", __func__,
                           reset_pin_params.sim_hndl,
                           reset_pin_params.reset_pin_info.puk,
                           reset_pin_params.reset_pin_info.puk_len,
                           reset_pin_params.reset_pin_info.new_pin,
                           reset_pin_params.reset_pin_info.new_pin_len,
                           reset_pin_params.reset_pin_info.type);

          /* Copy the content locally */
          *( (mmclient_sim_reset_pin_params_t*) data ) = reset_pin_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_RESET_PIN_REQ */

    case MSG_ID_SIM_RESET_PIN_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          reset_pin_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &reset_pin_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        } /* Type encode*/

        if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &reset_pin_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = reset_pin_status;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_RESET_PIN_RESP */

    case MSG_ID_SIM_SET_PIN_PROTECTION_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_pin_protection, data, sizeof(mmclient_sim_pin_protection_params_t));
          msg_data = buffer_pin_protection;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_pin_protection_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_pin_protection_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          pin_protection_params = *((mmclient_sim_pin_protection_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s pin=%s pin_len=%d "
                           "pin_operation=%d pin_type=%d", __func__,
                           pin_protection_params.sim_hndl,
                           pin_protection_params.lock_pin_info.pin,
                           pin_protection_params.lock_pin_info.pin_len,
                           pin_protection_params.lock_pin_info.pin_operation,
                           pin_protection_params.lock_pin_info.type);

          /* Copy the content locally */
          *( (mmclient_sim_pin_protection_params_t*) data ) = pin_protection_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_SET_PIN_PROTECTION_REQ */

    case MSG_ID_SIM_SET_PIN_PROTECTION_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          pin_protection_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &pin_protection_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        } /* Type encode*/

        if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &pin_protection_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = pin_protection_status;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_SET_PIN_PROTECTION_RESP */

    case MSG_ID_SIM_GET_PROPERTIES_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          sim_hndl = (char*)data;
          MMCLIENT_LOG_MED("%s(): Querying sim properties on SIM hndl %s\n", __func__, sim_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &sim_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &sim_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          MMCLIENT_LOG_MED("%s(): SIM handle to query info on on: %s\n", __func__, sim_hndl);
          strncpy(((char *) data), sim_hndl, MMCLIENT_MAX_SIM_HNDL_LEN);
        }
      }

      break; /* case MSG_ID_SIM_GET_PROPERTIES_REQ */

    case MSG_ID_SIM_GET_PROPERTIES_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;

          memcpy(buffer_props, data, sizeof(mmclient_sim_properties_t));
          msg_data = buffer_props;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_properties_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }
        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_properties_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          sim_props = *((mmclient_sim_properties_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: avail:%d imsi=%s mcc=%s mnc=%s iccid=%s",
                            __func__,
                            sim_props.availability,
                            sim_props.imsi,
                            sim_props.mcc,
                            sim_props.mnc,
                            sim_props.iccid);

          /* Copy the content locally */
          *( (mmclient_sim_properties_t*) data ) = sim_props;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_GET_PROPERTIES_RESP */

    case MSG_ID_SIM_REGISTER_IND_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_reg_ind, data, sizeof(mmclient_sim_register_ind_t));
          msg_data = buffer_reg_ind;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_register_ind_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_register_ind_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          register_ind_params = *((mmclient_sim_register_ind_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s validity_mask:%d\n",
                           __func__,
                           register_ind_params.sim_hndl,
                           register_ind_params.validity_mask);

          /* Copy the content locally */
          *( (mmclient_sim_register_ind_t*) data ) = register_ind_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_REGISTER_IND_REQ */

    case MSG_ID_SIM_REGISTER_IND_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          sim_reg_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &sim_reg_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_SIM, msg_id);
            goto bail;
          }
        }

        if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &sim_reg_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = sim_reg_status;
        }
      }

      break; /* case MSG_ID_SIM_REGISTER_IND_RESP */

    case MSG_ID_SIM_AVAILABILITY_IND:
    {
      if (TYPE_ENCODE == enc_type)
      {
        unsigned char *msg_data;
        memcpy(buffer_avail_ind, data, sizeof(sim_cb_availability_params_t));
        msg_data = buffer_avail_ind;

        if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                 msg_data,
                                                                 sizeof(sim_cb_availability_params_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
          goto bail;
        }

      } /* Type encode*/
      else if(TYPE_DECODE == enc_type)
      {
        unsigned char *msg_payload;
        if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                 &msg_payload,
                                                                 sizeof(sim_cb_availability_params_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
          goto bail;
        }

        sim_cb_avail_params = *((sim_cb_availability_params_t*) msg_payload);

        MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s avail:%d\n",
                         __func__,
                         sim_cb_avail_params.sim_hndl,
                         sim_cb_avail_params.sim_availability);

        /* Copy the content locally */
        *( (sim_cb_availability_params_t*) data ) = sim_cb_avail_params;
      } /* Type decode*/
    }

    break; /* case MSG_ID_SIM_AVAILABILITY_IND */

    case MSG_ID_SIM_PROPERTIES_IND:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_prop_ind, data, sizeof(sim_cb_properties_params_t));
          msg_data = buffer_prop_ind;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(sim_cb_properties_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(sim_cb_properties_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          sim_cb_props_params = *((sim_cb_properties_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s avail:%d imsi=%s mcc=%s mnc=%s",
                           __func__,
                           sim_cb_props_params.sim_hndl,
                           sim_cb_props_params.sim_properties.availability,
                           sim_cb_props_params.sim_properties.imsi,
                           sim_cb_props_params.sim_properties.mcc,
                           sim_cb_props_params.sim_properties.mnc);

          /* Copy the content locally */
          *( (sim_cb_properties_params_t*) data ) = sim_cb_props_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_PROPERTIES_IND */

    case MSG_ID_SIM_READ_RECORD_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_read_record_params, data, sizeof(mmclient_sim_read_record_params_t));
          msg_data = buffer_read_record_params;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_read_record_params_t )))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_read_record_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          read_record_params = *((mmclient_sim_read_record_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s file_id:0x%x path_len=%d"
                           " record=%d length=%d\n",
                           __func__,
                           read_record_params.sim_hndl,
                           read_record_params.file_info.file_id,
                           read_record_params.file_info.path_len,
                           read_record_params.record,
                           read_record_params.length);

          /* Copy the content locally */
          *( (mmclient_sim_read_record_params_t*) data ) = read_record_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_READ_RECORD_REQ */

    case MSG_ID_SIM_READ_RECORD_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_read_record_content, data, sizeof(mmclient_sim_record_content_t));
          msg_data = buffer_read_record_content;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_record_content_t )))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_record_content_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          record_content = *((mmclient_sim_record_content_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: content_valid=%d content_len:%d\n",
                           __func__,
                           record_content.content_valid,
                           record_content.content_len);

          /* Copy the content locally */
          *( (mmclient_sim_record_content_t*) data ) = record_content;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_READ_RECORD_RESP */

    case MSG_ID_SIM_READ_TRANSPARENT_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_read_transparent_params, data, sizeof(mmclient_sim_read_transparent_params_t));
          msg_data = buffer_read_transparent_params;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_read_transparent_params_t )))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_read_transparent_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          read_transparent_params = *((mmclient_sim_read_transparent_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s file_id:0x%x path_len=%d"
                           " offset=%d length=%d\n",
                           __func__,
                           read_transparent_params.sim_hndl,
                           read_transparent_params.file_info.file_id,
                           read_transparent_params.file_info.path_len,
                           read_transparent_params.offset,
                           read_transparent_params.length);

          /* Copy the content locally */
          *( (mmclient_sim_read_transparent_params_t*) data ) = read_transparent_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_READ_TRANSPARENT_REQ */

    case MSG_ID_SIM_READ_TRANSPARENT_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_read_transparent_content, data, sizeof(mmclient_sim_transparent_content_t));
          msg_data = buffer_read_transparent_content;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_sim_transparent_content_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_sim_transparent_content_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          transparent_content = *((mmclient_sim_transparent_content_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: content_valid=%d content_len:%d\n",
                           __func__,
                           transparent_content.content_valid,
                           transparent_content.content_len);

          /* Copy the content locally */
          *( (mmclient_sim_transparent_content_t*) data ) = transparent_content;
        } /* Type decode*/
      }

      break; /* case MSG_ID_SIM_READ_TRANSPARENT_RESP */


  case MSG_ID_SIM_GET_FILE_ATTRIBUTES_REQ:
    {
      if (TYPE_ENCODE == enc_type)
      {
        unsigned char *msg_data;
        memcpy(buffer_file_attrib_params, data, sizeof(mmclient_sim_get_file_attributes_params_t));
        msg_data = buffer_file_attrib_params;

        if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                 msg_data,
                                                                 sizeof(mmclient_sim_get_file_attributes_params_t )))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
          goto bail;
        }

      } /* Type encode*/
      else if(TYPE_DECODE == enc_type)
      {
        unsigned char *msg_payload;
        if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                 &msg_payload,
                                                                 sizeof(mmclient_sim_get_file_attributes_params_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
          goto bail;
        }

        file_attributes_params = *((mmclient_sim_get_file_attributes_params_t*) msg_payload);

        MMCLIENT_LOG_LOW("%s(): Decoded param struct: sim_hndl=%s file_id:0x%x path_len=%d\n",
                         __func__,
                         file_attributes_params.sim_hndl,
                         file_attributes_params.file_info.file_id,
                         file_attributes_params.file_info.path_len);

        /* Copy the content locally */
        *( (mmclient_sim_get_file_attributes_params_t*) data ) = file_attributes_params;
      } /* Type decode*/
    }

    break; /* case MSG_ID_SIM_GET_FILE_ATTRIBUTES_REQ */

  case MSG_ID_SIM_GET_FILE_ATTRIBUTES_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        unsigned char *msg_data;
        memcpy(buffer_file_attributes, data, sizeof(mmclient_sim_file_attributes_t));
        msg_data = buffer_file_attributes;

        if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                 msg_data,
                                                                 sizeof(mmclient_sim_file_attributes_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
          goto bail;
        }

      } /* Type encode*/
      else if(TYPE_DECODE == enc_type)
      {
        unsigned char *msg_payload;
        if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                 &msg_payload,
                                                                 sizeof(mmclient_sim_file_attributes_t)))
        {
          MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
          goto bail;
        }

        file_attributes = *((mmclient_sim_file_attributes_t*) msg_payload);

        MMCLIENT_LOG_LOW("%s(): Decoded param struct: is_valid=%d file_size:%d"
                         " file_id:%d file_type:%d rec_size:%d rec_count:%d\n",
                         __func__,
                         file_attributes.file_attributes_valid,
                         file_attributes.file_size,
                         file_attributes.file_id,
                         file_attributes.file_type,
                         file_attributes.rec_size,
                         file_attributes.rec_count);

        /* Copy the content locally */
        *( (mmclient_sim_file_attributes_t*) data ) = file_attributes;
      } /* Type decode*/
    }

    break; /* case MSG_ID_SIM_GET_FILE_ATTRIBUTES_RESP */

  } /* switch (msg_id) */

  rc = MM_SUCCESS;

bail:
    return rc;
}


/*============================================================================
  FUNCTION: mmclient_process_nw_reg_srvc_msgs
============================================================================*/
/*!
@brief
  Helper function to process NW Reg service related messages
*/
/*==========================================================================*/
static int mmclient_process_nw_reg_srvc_msgs
(
  mmclient_msg_id_t     msg_id,
  mmclient_enc_type_t   enc_type,
  DBusMessageIter       *args,
  void                  *data
)
{
  uint32_t i;
  int rc = MM_FAILURE;
  char *nad_hndl = NULL;
  char *nw_reg_hndl = NULL;
  mmclient_nw_reg_register_ind_t          register_ind_params;
  mmclient_nw_reg_register_params_t       nw_reg_register_params;
  mmclient_nw_reg_properties_t            nw_reg_props;
  mmclient_nw_reg_radio_settings_t        nw_reg_radio_settings;
  mmclient_nw_reg_radio_settings_params_t nw_reg_radio_settings_params;
  mmclient_attach_info_params_t           attach_params;
  mmclient_status_t nw_reg_rel_status;
  mmclient_status_t nw_reg_reg_ind_status;
  mmclient_status_t nw_reg_register_status;
  mmclient_status_t nw_reg_set_radio_settings_status;
  mmclient_status_t nw_reg_scan_status;
  mmclient_status_t attach_res;
  mmclient_attach_t attach_info;
  nw_reg_cb_properties_params_t     nw_reg_cb_props_params;
  nw_reg_cb_scan_operators_params_t nw_reg_cb_scan_params;
  /*Todo: use a common buffer */
  unsigned char buffer_reg_ind[sizeof(mmclient_nw_reg_register_ind_t)];
  unsigned char buffer_attach[sizeof(mmclient_attach_info_params_t)];
  unsigned char buffer_reg_nw[sizeof(mmclient_nw_reg_register_params_t)];
  unsigned char buffer_radio_settings[sizeof(mmclient_nw_reg_radio_settings_params_t)];
  unsigned char buffer_nw_reg_cb_ind[sizeof(nw_reg_cb_properties_params_t)];
  unsigned char buffer_nw_reg_scan_cb_ind[sizeof(nw_reg_cb_scan_operators_params_t)];
  unsigned char buffer_props[sizeof(mmclient_nw_reg_properties_t)];
  unsigned char buffer_scan[sizeof(mmclient_nw_reg_scanned_operators_t)];

  DBusMessageIter iter_struct;

  if (MSG_ID_INVALID == msg_id || !args || !data)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!", __func__);
    goto bail;
  }

  switch (msg_id)
  {
    case MSG_ID_NW_REG_GET_SRVC_HNDL_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nad_hndl = (char*) data;
          MMCLIENT_LOG_MED("%s(): Requesting NW reg hndl for NAD handle: %s\n", __func__, nad_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nad_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }

        }
        else if(TYPE_DECODE == enc_type)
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

          strncpy(((char *) data), nad_hndl, MMCLIENT_MAX_NW_REG_HNDL_LEN);
          MMCLIENT_LOG_MED("%s(): NAD handle copied locally (data): %s\n", __func__, (char*) data);
        }
      }

      break; /* case MSG_ID_NW_REG_GET_SRVC_HNDL_REQ */

    case MSG_ID_NW_REG_GET_SRVC_HNDL_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_hndl = (char*) data;
          MMCLIENT_LOG_MED("%s(): Sending NW Reg hndl for NAD handle: %s\n", __func__, nw_reg_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &nw_reg_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          strncpy(((char *) data), nw_reg_hndl, MMCLIENT_MAX_NW_REG_HNDL_LEN);
          MMCLIENT_LOG_MED("%s(): NW reg handle returned from server: %s\n", __func__, (char*)nw_reg_hndl);
        }

      }

      break; /* case MSG_ID_NW_REG_GET_SRVC_HNDL_RESP */

    case MSG_ID_NW_REG_RELEASE_SRVC_HNDL_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_hndl = (char*)data;
          MMCLIENT_LOG_MED("%s(): Releasing NW Reg hndl %s\n", __func__, nw_reg_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &nw_reg_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          MMCLIENT_LOG_MED("%s(): NW Reg handle to be released from server: %s\n", __func__, nw_reg_hndl);
          strncpy(((char *) data), nw_reg_hndl, MMCLIENT_MAX_NW_REG_HNDL_LEN);
        }
      }

      break; /* case MSG_ID_NW_REG_RELEASE_SRVC_HNDL_REQ */

    case MSG_ID_NW_REG_RELEASE_SRVC_HNDL_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_rel_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nw_reg_rel_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_rel_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = nw_reg_rel_status;
        }
      }

      break; /* case MSG_ID_NW_REG_RELEASE_SRVC_HNDL_RESP */

    case MSG_ID_NW_REG_GET_OPERATOR_REQ:
    case MSG_ID_NW_REG_GET_PROPERTIES_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_hndl = (char*)data;
          MMCLIENT_LOG_MED("%s(): Querying nw reg properties/operator on NW Reg hndl %s\n",
                           __func__, nw_reg_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nw_reg_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          MMCLIENT_LOG_MED("%s(): NW Reg handle to query info on on: %s\n",
                           __func__, nw_reg_hndl);
          strncpy(((char *) data), nw_reg_hndl, MMCLIENT_MAX_NW_REG_HNDL_LEN);
        }
      }

      break; /* case MSG_ID_NW_REG_GET_PROPERTIES_REQ */
             /* case MSG_ID_NW_REG_GET_OPERATOR_REQ (same encoding and decoding)  */

    case MSG_ID_NW_REG_GET_OPERATOR_RESP: /* Same case for both */
    case MSG_ID_NW_REG_GET_PROPERTIES_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;

          memcpy(buffer_props, data, sizeof(mmclient_nw_reg_properties_t));
          msg_data = buffer_props;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_nw_reg_properties_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }
        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_nw_reg_properties_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          nw_reg_props = *((mmclient_nw_reg_properties_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: status:%d mcc=%s mnc=%s cell_id=%d sig=%d",
                           __func__,
                           nw_reg_props.status,
                           nw_reg_props.mcc,
                           nw_reg_props.mnc,
                           nw_reg_props.cell_id,
                           nw_reg_props.signal_strength);

          /* Copy the content locally */
          *( (mmclient_nw_reg_properties_t*) data ) = nw_reg_props;
        } /* Type decode*/

      }

      break; /* case MSG_ID_NW_REG_GET_PROPERTIES_RESP */
             /* case MSG_ID_NW_REG_GET_OPERATOR_RESP (same case) */

    case MSG_ID_NW_REG_REGISTER_NETWORK_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;

          memcpy(buffer_reg_nw, data, sizeof(mmclient_nw_reg_register_params_t));
          msg_data = buffer_reg_nw;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_nw_reg_register_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }
        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_nw_reg_register_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          nw_reg_register_params = *((mmclient_nw_reg_register_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: nw_reg_hndl:%s mcc=%s mnc=%s "
                           "sys_sel_pref=%d tech=%d\n",
                           __func__,
                           nw_reg_register_params.nw_reg_hndl,
                           nw_reg_register_params.register_info.mcc,
                           nw_reg_register_params.register_info.mnc,
                           nw_reg_register_params.register_info.system_sel_pref,
                           nw_reg_register_params.register_info.technology);

          /* Copy the content locally */
          *( (mmclient_nw_reg_register_params_t*) data ) = nw_reg_register_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_NW_REG_REGISTER_NETWORK_REQ */

    case MSG_ID_NW_REG_REGISTER_NETWORK_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_register_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nw_reg_register_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_register_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = nw_reg_register_status;
        }
      }

      break; /* case MSG_ID_NW_REG_REGISTER_NETWORK_RESP */

    case MSG_ID_NW_REG_SCAN_OPERATORS_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_hndl = (char*)data;
          MMCLIENT_LOG_MED("%s(): Requesting nw reg scan with NW Reg hndl %s\n",
                           __func__, nw_reg_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nw_reg_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          MMCLIENT_LOG_MED("%s(): NW Reg handle to perform network scan with: %s\n",
                           __func__, nw_reg_hndl);
          strncpy(((char *) data), nw_reg_hndl, MMCLIENT_MAX_NW_REG_HNDL_LEN);
        }
      }

      break; /* case MSG_ID_NW_REG_SCAN_OPERATORS_REQ */

    case MSG_ID_NW_REG_SCAN_OPERATORS_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_scan_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nw_reg_scan_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_scan_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = nw_reg_scan_status;
        }
      }

      break; /* case MSG_ID_NW_REG_SCAN_OPERATORS_RESP */

    case MSG_ID_NW_REG_GET_RADIO_SETTINGS_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_hndl = (char*)data;
          MMCLIENT_LOG_MED("%s(): Querying nw reg radio settings on NW Reg hndl %s\n",
                           __func__, nw_reg_hndl);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING, &nw_reg_hndl))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                             __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if(TYPE_DECODE == enc_type)
        {
          /* DBus low-level library does not provide a good mechanism to send void pointers
          as a result we will encode the char* nad_hndl pointer as DBUS_TYPE_STRING */
          if (DBUS_TYPE_STRING  == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
            goto bail;
          }

          MMCLIENT_LOG_MED("%s(): NW Reg handle to query radio settings on: %s\n",
                           __func__, nw_reg_hndl);
          strncpy(((char *) data), nw_reg_hndl, MMCLIENT_MAX_NW_REG_HNDL_LEN);
        }
      }

      break; /* case MSG_ID_NW_REG_GET_RADIO_SETTINGS_REQ */

    case MSG_ID_NW_REG_GET_RADIO_SETTINGS_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_radio_settings, data, sizeof(mmclient_nw_reg_radio_settings_params_t));
          msg_data = buffer_radio_settings;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_nw_reg_radio_settings_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_nw_reg_radio_settings_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          nw_reg_radio_settings_params = *((mmclient_nw_reg_radio_settings_params_t*) msg_payload);

          MMCLIENT_LOG_ERR("%s(): Decoded param struct: validity_mask:0x%x "
                           "gsm_band=0x%x umts_band=0x%x tech_pref=%d\n", __func__,
                           nw_reg_radio_settings_params.radio_settings.validity_mask,
                           nw_reg_radio_settings_params.radio_settings.gsm_band,
                           nw_reg_radio_settings_params.radio_settings.umts_band,
                           nw_reg_radio_settings_params.radio_settings.tech_pref);

          /* Copy the content locally */
          *( (mmclient_nw_reg_radio_settings_t*) data ) = nw_reg_radio_settings_params.radio_settings;
        } /* Type decode*/
      }

      break; /* case MSG_ID_NW_REG_GET_RADIO_SETTINGS_RESP */

    case MSG_ID_NW_REG_SET_RADIO_SETTINGS_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_radio_settings, data, sizeof(mmclient_nw_reg_radio_settings_params_t));
          msg_data = buffer_radio_settings;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_nw_reg_radio_settings_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_nw_reg_radio_settings_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          nw_reg_radio_settings_params = *((mmclient_nw_reg_radio_settings_params_t*) msg_payload);

          MMCLIENT_LOG_ERR("%s(): Decoded param struct: nw_reg_hndl=%s validity_mask:0x%x "
                           "gsm_band=0x%x umts_band=0x%x tech_pref=%d\n", __func__,
                           nw_reg_radio_settings_params.nw_reg_hndl,
                           nw_reg_radio_settings_params.radio_settings.validity_mask,
                           nw_reg_radio_settings_params.radio_settings.gsm_band,
                           nw_reg_radio_settings_params.radio_settings.umts_band,
                           nw_reg_radio_settings_params.radio_settings.tech_pref);

          /* Copy the content locally */
          *( (mmclient_nw_reg_radio_settings_params_t*) data ) = nw_reg_radio_settings_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_NW_REG_SET_RADIO_SETTINGS_REQ */

    case MSG_ID_NW_REG_SET_RADIO_SETTINGS_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_set_radio_settings_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nw_reg_set_radio_settings_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_set_radio_settings_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = nw_reg_set_radio_settings_status;
        }
      }

      break; /* case MSG_ID_NW_REG_SET_RADIO_SETTINGS_RESP */

    case MSG_ID_NW_REG_REGISTER_IND_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_reg_ind, data, sizeof(mmclient_nw_reg_register_ind_t));
          msg_data = buffer_reg_ind;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_nw_reg_register_ind_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_nw_reg_register_ind_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          register_ind_params = *((mmclient_nw_reg_register_ind_t*) msg_payload);

          MMCLIENT_LOG_ERR("%s(): Decoded param struct: nw_reg_hndl=%s validity_mask:0x%x\n", __func__,
                           register_ind_params.nw_reg_hndl,
                           register_ind_params.validity_mask);

          /* Copy the content locally */
          *( (mmclient_nw_reg_register_ind_t*) data ) = register_ind_params;
        } /* Type decode*/

      }

      break; /* case MSG_ID_NW_REG_PROPERTIES_REGISTER_IND_REQ */

    case MSG_ID_NW_REG_REGISTER_IND_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nw_reg_reg_ind_status = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &nw_reg_reg_ind_status))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nw_reg_reg_ind_status);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = nw_reg_reg_ind_status;
        }

      }

      break; /* case MSG_ID_NW_REG_PROPERTIES_REGISTER_IND_RESP */

    case MSG_ID_ATTACH_GET_STATUS_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          nad_hndl = (char*) data;

           /* NAD Handle */
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_STRING , &(nad_hndl)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode NAD handle for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          /* Read NAD information */
          if (DBUS_TYPE_STRING == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &nad_hndl);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          /* Copy the content locally */
          strncpy(((char *) data), nad_hndl, MMCLIENT_MAX_NAD_HNDL_LEN);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

      }

      break; /* case MSG_ID_ATTACH_GET_STATUS_REQ */

    case MSG_ID_ATTACH_GET_STATUS_RESP:
      {
        if (TYPE_ENCODE == enc_type)
        {
          attach_info = *((mmclient_attach_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT32, &attach_info))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_UINT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &attach_info);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *((mmclient_attach_t*) data) = attach_info;
        }

      }

      break; /* case MSG_ID_ATTACH_GET_STATUS_RESP */


    case MSG_ID_ATTACH_SET_ATTACH_REQ:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;
          memcpy(buffer_attach, data, sizeof(mmclient_attach_info_params_t));
          msg_data = buffer_attach;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(mmclient_attach_info_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(mmclient_attach_info_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          attach_params = *((mmclient_attach_info_params_t*) msg_payload);

          MMCLIENT_LOG_ERR("%s(): Decoded param struct: nad_hndl=%s attach_info=%d\n", __func__,
                           attach_params.nad_hndl,
                           attach_params.attach_info);

          /* Copy the content locally */
          *( (mmclient_attach_info_params_t*) data ) = attach_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_ATTACH_SET_ATTACH_REQ */

    case MSG_ID_ATTACH_SET_ATTACH_RESP:
      {
         if (TYPE_ENCODE == enc_type)
        {
          attach_res = *((mmclient_status_t*) data);
          if (!dbus_message_iter_append_basic(args, DBUS_TYPE_INT32, &attach_res))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                        __func__, SRVC_ID_NW_REG, msg_id);
            goto bail;
          }
        }
        else if (TYPE_DECODE == enc_type)
        {
          if (DBUS_TYPE_INT32 == dbus_message_iter_get_arg_type(args))
          {
            dbus_message_iter_get_basic(args, &attach_res);
          }
          else
          {
            MMCLIENT_LOG_ERR("%s(): unexpected arguments received!\n", __func__);
            goto bail;
          }

          *( (mmclient_status_t*) data) = attach_res;
        }

      }

      break; /* case MSG_ID_NW_REG_GET_RADIO_SETTINGS_RESP */

    case MSG_ID_NW_REG_PROPERTIES_IND:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;

          memcpy(buffer_nw_reg_cb_ind, data, sizeof(nw_reg_cb_properties_params_t));
          msg_data = buffer_nw_reg_cb_ind;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(nw_reg_cb_properties_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(nw_reg_cb_properties_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          nw_reg_cb_props_params = *((nw_reg_cb_properties_params_t*) msg_payload);

          MMCLIENT_LOG_LOW("%s(): Decoded param struct: nw_reg_hndl=%s status:%d mcc=%s mnc=%s "
                           "lac=%d cell_id=%d\n",
                           __func__,
                           nw_reg_cb_props_params.nw_reg_hndl,
                           nw_reg_cb_props_params.nw_reg_properties.status,
                           nw_reg_cb_props_params.nw_reg_properties.mcc,
                           nw_reg_cb_props_params.nw_reg_properties.mnc,
                           nw_reg_cb_props_params.nw_reg_properties.lac,
                           nw_reg_cb_props_params.nw_reg_properties.cell_id);

          /* Copy the content locally */
          *( (nw_reg_cb_properties_params_t*) data ) = nw_reg_cb_props_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_NW_REG_PROPERTIES_IND */

    case MSG_ID_NW_REG_SCAN_OPERATORS_IND:
      {
        if (TYPE_ENCODE == enc_type)
        {
          unsigned char *msg_data;

          memcpy(buffer_nw_reg_scan_cb_ind, data, sizeof(nw_reg_cb_scan_operators_params_t));
          msg_data = buffer_nw_reg_scan_cb_ind;

          if (MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                   msg_data,
                                                                   sizeof(nw_reg_cb_scan_operators_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* Type encode*/
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload;
          if (MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                   &msg_payload,
                                                                   sizeof(nw_reg_cb_scan_operators_params_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          nw_reg_cb_scan_params = *((nw_reg_cb_scan_operators_params_t*) msg_payload);

          if (nw_reg_cb_scan_params.nw_reg_scanned_operators.num_operators > 0)
          {
            MMCLIENT_LOG_MED("%s(): Decoded param struct:"
                             " nw_reg_hndl=%s num_operators=%d status[0]=%d"
                             " mcc[0]=%s mnc[0]=%s name[0]=[%s]\n",
                             __func__,
                             nw_reg_cb_scan_params.nw_reg_hndl,
                             nw_reg_cb_scan_params.nw_reg_scanned_operators.num_operators,
                             nw_reg_cb_scan_params.nw_reg_scanned_operators.operators[0].status,
                             nw_reg_cb_scan_params.nw_reg_scanned_operators.operators[0].mcc,
                             nw_reg_cb_scan_params.nw_reg_scanned_operators.operators[0].mnc,
                             nw_reg_cb_scan_params.nw_reg_scanned_operators.operators[0].operator_name);
          }
          else
          {
            MMCLIENT_LOG_MED("%s(): Decoded param struct: nw_reg_hndl=%s num_operators=0\n",
                           __func__,
                           nw_reg_cb_scan_params.nw_reg_hndl);
          }

          /* Copy the content locally */
          *( (nw_reg_cb_scan_operators_params_t*) data ) = nw_reg_cb_scan_params;
        } /* Type decode*/
      }

      break; /* case MSG_ID_NW_REG_SCAN_OPERATORS_IND */

    } /* switch (msg_id) */

    rc = MM_SUCCESS;

bail:
    return rc;
}

/*============================================================================
  FUNCTION: mmclient_process_bandwidth_srvc_msgs
============================================================================*/
/*!
@brief
  Helper function to process bandwitdth related messages
*/
/*==========================================================================*/
static int mmclient_process_bandwidth_srvc_msgs
(
  mmclient_msg_id_t     msg_id,
  mmclient_enc_type_t   enc_type,
  DBusMessageIter       *args,
  void                  *data
)
{
  int rc = MM_FAILURE;
  unsigned char  *nad_hndl = NULL;
  uint16_t bw_resp = MM_FAILURE;
  mmclient_bw_ind_container_t  bw_ind_cb_params;
  mmclient_bw_query_t          bw_query;

  if (MSG_ID_INVALID == msg_id || !args || !data)
  {
    MMCLIENT_LOG_ERR("%s(): invalid params!", __func__);
    goto bail;
  }

  switch(msg_id)
  {
    case MSG_ID_BANDWIDTH_IND_REG_REQ:
    case MSG_ID_BANDWIDTH_QUERY_REQ:
    {
        if(TYPE_ENCODE == enc_type)
        {
          unsigned char buffer[sizeof(mmclient_bw_query_t)];
          unsigned char *msg_data = NULL;
          bw_query = *((mmclient_bw_query_t*) data);
          memcpy(buffer, &bw_query, sizeof(mmclient_bw_query_t));
          msg_data = buffer;

          if(MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                  msg_data,
                                                                  sizeof(mmclient_bw_query_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* TYPE_ENCODE */
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload = NULL;
          if(MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                  &msg_payload,
                                                                  sizeof(mmclient_bw_query_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          bw_query = *((mmclient_bw_query_t *)msg_payload);

          MMCLIENT_LOG_MED("%s() Decoded params Nad handle %s Evt %d \n", __func__,
                                                                       bw_query.nad_hndl,
                                                                       bw_query.evt);
          /* Copy the content locally */
          *((mmclient_bw_query_t*)data) = bw_query;

        } /* TYPE_DECODE */

    }

      break; /* case MSG_ID_BANDWIDTH_QUERY_REQ || MSG_ID_BANDWIDTH_IND_REG_REQ*/

    case MSG_ID_BANDWIDTH_IND_REG_RESP:
    {
      if (TYPE_ENCODE == enc_type)
      {
        bw_resp = *((uint16_t*) data);
        MMCLIENT_LOG_MED("%s(): Sending BW ind reg response : %s\n", __func__,
                                                               (bw_resp == MM_SUCCESS)? "Success":"Failure");
        if (!dbus_message_iter_append_basic(args, DBUS_TYPE_UINT16, &bw_resp))
        {
          MMCLIENT_LOG_ERR("%s(): failed to encode response msg for srvc_id [%d]:msg_id [%d]!\n",
                      __func__, SRVC_ID_BW_REG, msg_id);
          goto bail;
        }
      }
      else if(TYPE_DECODE == enc_type)
      {
        if (DBUS_TYPE_UINT16 == dbus_message_iter_get_arg_type(args))
        {
          dbus_message_iter_get_basic(args, &bw_resp);
        }
        else
        {
          MMCLIENT_LOG_ERR("%s(): unexpected argument type received!\n", __func__);
          goto bail;
        }

        MMCLIENT_LOG_MED("%s(): BW ind reg response: %d\n", __func__, bw_resp);
        *( (int*) data ) = bw_resp;
      }

    }

      break; /* case MSG_ID_BANDWIDTH_IND_REG_RESP */

    case MSG_ID_BANDWIDTH_QUERY_RESP:
    case MSG_ID_BANDWIDTH_THROUGHPUT_IND:
      {
        if(TYPE_ENCODE == enc_type)
        {
          unsigned char buffer[sizeof(mmclient_bw_ind_container_t)];
          unsigned char *msg_data = NULL;
          bw_ind_cb_params = *((mmclient_bw_ind_container_t*) data);
          memcpy(buffer, &bw_ind_cb_params, sizeof(mmclient_bw_ind_container_t));
          msg_data = buffer;

          if(MM_SUCCESS != mmclient_dbus_encode_msg_as_byte_array(args,
                                                                  msg_data,
                                                                  sizeof(mmclient_bw_ind_container_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to encode message as byte array!\n", __func__);
            goto bail;
          }

        } /* TYPE_ENCODE */
        else if(TYPE_DECODE == enc_type)
        {
          unsigned char *msg_payload = NULL;
          if(MM_SUCCESS != mmclient_dbus_decode_msg_as_byte_array(args,
                                                                  &msg_payload,
                                                                  sizeof(mmclient_bw_ind_container_t)))
          {
            MMCLIENT_LOG_ERR("%s(): failed to decode message as byte array!\n", __func__);
            goto bail;
          }

          bw_ind_cb_params = *((mmclient_bw_ind_container_t *)msg_payload);

          MMCLIENT_LOG_MED("%s() Decoded params Nad handle %s Evt %d \n", __func__,
                                                                       bw_ind_cb_params.nad_hndl,
                                                                       bw_ind_cb_params.evt);
          /* Copy the content locally */
          *((mmclient_bw_ind_container_t*)data) = bw_ind_cb_params;

        } /* TYPE_DECODE */
      }
      break; /*case MSG_ID_BANDWIDTH_QUERY_RESP || case MSG_ID_BANDWIDTH_THROUGHPUT_IND */



    default:
      MMCLIENT_LOG_ERR("%s(): Unrecognized msg id %d!", __func__, msg_id);
      goto bail;
      break;

  }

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

  if (!args || !msg_hdr)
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

  if (!iter || !msg)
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
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to encode DATA message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_PROFILE:
    rc = mmclient_process_profile_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to encode PROFILE message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_NW_REG:
    rc = mmclient_process_nw_reg_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to encode NW Reg message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_SIM:
    rc = mmclient_process_sim_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to encode SIM message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_DEVICE:
    break;

  case SRVC_ID_DATA_SYSTEM:
    break;

  case SRVC_ID_BW_REG:
    rc = mmclient_process_bandwidth_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to encode BW message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_MDMMGR:
    /* There is no message as of now which requires encoding and decoding for
       modem manager service */
    rc = MM_SUCCESS;
    break;

  default:
    MMCLIENT_LOG_ERR("%s(): unknown srvc_id [%d]\n", __func__, srvc_id);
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
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to decode DATA message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_PROFILE:
    rc = mmclient_process_profile_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to decode PROFILE message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_NW_REG:
    MMCLIENT_LOG_ERR("%s(): Processing nw reg srvc message [%d]\n", __func__, msg_id);
    rc = mmclient_process_nw_reg_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to decode NW Reg message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_SIM:
    MMCLIENT_LOG_ERR("%s(): Processing sim srvc message [%d]\n", __func__, msg_id);
    rc = mmclient_process_sim_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to decode SIM message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_DEVICE:
    break;

  case SRVC_ID_DATA_SYSTEM:
    break;

  case SRVC_ID_BW_REG:
    rc = mmclient_process_bandwidth_srvc_msgs(msg_id, enc_type, args, data);
    if (MM_SUCCESS != rc)
    {
      MMCLIENT_LOG_ERR("%s(): failed to decode BW message ID [%d]\n", __func__, msg_id);
    }
    break;

  case SRVC_ID_MDMMGR:
    /* There is no message as of now which requires encoding and decoding for
       modem manager service */
    rc = MM_SUCCESS;
    break;

  default:
    MMCLIENT_LOG_ERR("%s(): unknown srvc_id [%d]\n", __func__, srvc_id);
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
    MMCLIENT_LOG_ERR("%s(): failed to send reply message!\n", __func__);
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

  if (!conn || !hdr || !msg)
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

  if (!conn || !hdr || !data || !msg)
  {
    MMCLIENT_LOG_ERR("%s(): invalid input params!\n", __func__);
    return rc;
  }

  MMCLIENT_LOG_LOW("%s(): dbus send signal invoked.\n", __func__);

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
    MMCLIENT_LOG_ERR("%s(): failed to send reply message!\n", __func__);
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
