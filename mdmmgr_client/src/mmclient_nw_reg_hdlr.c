/******************************************************************************

             M M C L I E N T _ N W _ R E G _ H D L R . C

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

#include "mmclient_util.h"
#include "mmclient_msg.h"
#include "mmclient_dbus.h"
#define VAR_UNUSED(X) (void)(X)

#define NW_STUB 0
#define NW_STUB_REG 0

typedef uint8_t boolean;
#define MM_FALSE 0
#define MM_TRUE 1

#define MMCLIENT_MAX_NW_REG_CLIENT  (10)

typedef struct
{
  boolean                      valid;
  mmclient_nw_reg_hndl_t       st_hndl;
  mmclient_nw_reg_ind_cb_fn_t  mmclient_cb_func;
  void                         *user_data;
  char                         nw_reg_hndl[MMCLIENT_MAX_NW_REG_HNDL_LEN];
} mmclient_nw_reg_client_info_t;

static mmclient_nw_reg_client_info_t mm_nw_reg_client_info[MMCLIENT_MAX_NW_REG_CLIENT];

/*===========================================================================
  FUNCTION  mmclient_nw_reg_get_srvc_hndl
===========================================================================*/
/*!
@brief
  Used to get network registration service handle. This handle can be used
  by the caller to exercise network service related functionalities.

@return
  mmclient_nw_reg_hndl_t reference

@arg nad_hndl - Data call handle
@arg user_data - any information which the caller wants to pass along

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_nw_reg_hndl_t mmclient_nw_reg_get_srvc_hndl
(
  mmclient_nad_hndl_t  nad_hndl,
  void                 *user_data
)
{
  /*Use the IPC to invoke acquire NW Reg service handle from Modem Manager on the NAD
  instance corresponding to the NAD handle provided here*/
  int i,ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;
  char nw_reg_hndl[MMCLIENT_MAX_NW_REG_HNDL_LEN];

  MMCLIENT_LOG_ERR("%s(): Running mmclient_nw_reg_get_srvc_hndl\n", __func__);

  if (NW_STUB)
  {
    char *nw_reg_hndl = "nw_reg_hndlX";
    return (mmclient_nw_reg_hndl_t) nw_reg_hndl;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
     if(!mm_nw_reg_client_info[i].valid)
       break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    /*Error. No more NW Reg handles*/
    MMCLIENT_LOG_ERR("%s(): No more handles available!\n", __func__);
    return NULL;
  }
  else
  {
    dbus_client_state = mmclient_get_connection_state();
    if (!dbus_client_state)
    {
      MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
      goto bail;
    }

    conn = dbus_client_state->conn;
    if (!conn)
    {
      MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
      goto bail;
    }

    /* Get message object */
    message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_GET_SRVC_HNDL_REQ, NULL);
    if(!message)
    {
      MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
      goto bail;
    }

    /* Prepare message header */
    msg_hdr = mmclient_get_msg_hdr();
    msg_hdr->srvc_id = SRVC_ID_NW_REG;
    msg_hdr->msg_id = MSG_ID_NW_REG_GET_SRVC_HNDL_REQ;
    msg_hdr->client_id = dbus_client_state->client_id;

    /*mmclient_lookup_nad_info(nh)*/

    ret = mmclient_dbus_send_msg_sync(conn,
                                      message,
                                      msg_hdr,
                                      (void*) nad_hndl,
                                      (void*)&nw_reg_hndl);

    if(ret == MM_SUCCESS)
    {
      mm_nw_reg_client_info[i].valid = MM_TRUE;
      mm_nw_reg_client_info[i].user_data = user_data;
      snprintf(mm_nw_reg_client_info[i].nw_reg_hndl,
               MMCLIENT_MAX_NW_REG_HNDL_LEN,
               nw_reg_hndl);
      mm_nw_reg_client_info[i].st_hndl = (mmclient_nw_reg_hndl_t) mm_nw_reg_client_info[i].nw_reg_hndl;

      MMCLIENT_LOG_MED("%s(): Returning store handle %p for NW_REG handle %s index %d!\n", __func__,
                       mm_nw_reg_client_info[i].st_hndl,
                       mm_nw_reg_client_info[i].nw_reg_hndl,
                       i);

      return mm_nw_reg_client_info[i].st_hndl;
    }
  }

bail:
  return NULL;

}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_release_srvc_hndl
===========================================================================*/
/*!
@brief
  Release the network service handle

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_release_srvc_hndl
(
  mmclient_nw_reg_hndl_t nw_reg_hndl
)
{
  int i, ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;

  if (NW_STUB)
  {
    return MMCLIENT_SUCCESS;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
     if(mm_nw_reg_client_info[i].valid &&
        mm_nw_reg_client_info[i].st_hndl == nw_reg_hndl)
       break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    /*Error. No matching NW Reg handles to release*/
    MMCLIENT_LOG_ERR("%s(): Matching handle not found!\n", __func__);
    return MMCLIENT_FAILURE;
  }
  else
  {
    dbus_client_state = mmclient_get_connection_state();
    if (!dbus_client_state)
    {
      MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
      goto bail;
    }

    conn = dbus_client_state->conn;
    if (!conn)
    {
      MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
      goto bail;
    }

    /* Get message object */
    message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_RELEASE_SRVC_HNDL_REQ, NULL);
    if(!message)
    {
      MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
      goto bail;
    }

    /* Prepare message header */
    msg_hdr = mmclient_get_msg_hdr();
    msg_hdr->srvc_id = SRVC_ID_NW_REG;
    msg_hdr->msg_id = MSG_ID_NW_REG_RELEASE_SRVC_HNDL_REQ;
    msg_hdr->client_id = dbus_client_state->client_id;

    ret = mmclient_dbus_send_msg( conn,
                                  message,
                                  msg_hdr,
                                  TYPE_ENCODE,
                                  (void*)&(mm_nw_reg_client_info[i].nw_reg_hndl));

    mm_nw_reg_client_info[i].valid = MM_FALSE;
    mm_nw_reg_client_info[i].st_hndl = NULL;
    mm_nw_reg_client_info[i].mmclient_cb_func = NULL;
    mm_nw_reg_client_info[i].user_data = NULL;
  }

  if(ret == MM_SUCCESS)
    return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_properties_register_ind
===========================================================================*/
/*!
@brief
  Function to register for network service related indications

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg cb_fn - Callback to be invoked when one of the registered events happen
@arg validity_mask - bitmask to indicate which indications caller is
                     interested in
@arg *user_data - any information user wishes to pass along

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_properties_register_ind
(
  mmclient_nw_reg_hndl_t          nw_reg_hndl,
  mmclient_nw_reg_ind_cb_fn_t     cb_fn,
  mmclient_nw_reg_validity_mask_t validity_mask,
  void*                           user_data
)
{
  int i;
  int ret = MM_FAILURE;
  int reti = MM_FAILURE;

  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;
  mmclient_nw_reg_register_ind_t register_ind;

  if (NW_STUB_REG)
  {
    return MMCLIENT_SUCCESS;
  }

  VAR_UNUSED(user_data);

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
    if(mm_nw_reg_client_info[i].valid &&
         mm_nw_reg_client_info[i].st_hndl == nw_reg_hndl)
      break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    /*Error. No matching NW_REG handles*/
    return MMCLIENT_FAILURE;
  }

  MMCLIENT_LOG_MED("%s(): Setting cb function \n", __func__);

  dbus_client_state = mmclient_get_connection_state();
  if (!dbus_client_state)
  {
    MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
    goto bail;
  }

  conn = dbus_client_state->conn;
  if (!conn)
  {
    MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
    goto bail;
  }

  /* Get message object */
  message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_REGISTER_IND_REQ, NULL);
  if(!message)
  {
    MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
    goto bail;
  }

  /* Prepare message reply */
  msg_hdr = mmclient_get_msg_hdr();
  msg_hdr->srvc_id = SRVC_ID_NW_REG;
  msg_hdr->msg_id = MSG_ID_NW_REG_REGISTER_IND_REQ;
  msg_hdr->client_id = dbus_client_state->client_id;

  strncpy(register_ind.nw_reg_hndl,
          mm_nw_reg_client_info[i].nw_reg_hndl,
          MMCLIENT_MAX_NW_REG_HNDL_LEN);
  register_ind.validity_mask = validity_mask;

  ret = mmclient_dbus_send_msg_sync( conn,
                                     message,
                                     msg_hdr,
                                     (void*)&register_ind,
                                     (void*)&reti);

  if(ret == MM_SUCCESS)
  {
    if(reti == MM_SUCCESS)
    {
      MMCLIENT_LOG_MED("%s(): Register ind succeeded, setting local call back\n", __func__);
      mm_nw_reg_client_info[i].mmclient_cb_func = cb_fn;
      mm_nw_reg_client_info[i].user_data = user_data;
      return MMCLIENT_SUCCESS;
    }
  }

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_get_properties
===========================================================================*/
/*!
@brief
  Function to query for the registered network properties

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg *nw_reg_properties - out param which will get filled with the
                          network properties

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_get_properties
(
  mmclient_nw_reg_hndl_t       nw_reg_hndl,
  mmclient_nw_reg_properties_t *nw_reg_properties
)
{
  int i;
  int ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;

  if (NW_STUB)
  {
    nw_reg_properties->mode = MMCLIENT_NW_REG_MODE_AUTO;
    nw_reg_properties->status = MMCLIENT_NW_REG_STATUS_REGISTERED;
    nw_reg_properties->lac = 42;
    nw_reg_properties->cell_id = 42;
    nw_reg_properties->technology = MMCLIENT_NW_REG_TECH_GSM;
    nw_reg_properties->signal_strength= 42;

    strncpy(nw_reg_properties->mcc, "405", MMCLIENT_MCC_LEN+1);
    strncpy(nw_reg_properties->mnc, "874", MMCLIENT_MNC_LEN+1);
    strncpy(nw_reg_properties->operator_name, "StubbedPropertyOperator", MMCLIENT_OPERATOR_NAME_LEN+1);

    return MMCLIENT_SUCCESS;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
     if(mm_nw_reg_client_info[i].valid &&
        mm_nw_reg_client_info[i].st_hndl == nw_reg_hndl)
       break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    /*Error. No matching NW_REG handles to release*/
    return MMCLIENT_FAILURE;
  }
  else
  {
    dbus_client_state = mmclient_get_connection_state();
    if (!dbus_client_state)
    {
      MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
      goto bail;
    }

    conn = dbus_client_state->conn;
    if (!conn)
    {
      MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
      goto bail;
    }

    /* Get message object */
    message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_GET_PROPERTIES_REQ, NULL);
    if(!message)
    {
      MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
      goto bail;
    }

    /* Prepare message reply */
    msg_hdr = mmclient_get_msg_hdr();
    msg_hdr->srvc_id = SRVC_ID_NW_REG;
    msg_hdr->msg_id = MSG_ID_NW_REG_GET_PROPERTIES_REQ;
    msg_hdr->client_id = dbus_client_state->client_id;

    ret = mmclient_dbus_send_msg_sync(conn,
                                      message,
                                      msg_hdr,
                                      (void*)(mm_nw_reg_client_info[i].nw_reg_hndl),
                                      (void*) nw_reg_properties);
  }

  if(ret != MM_SUCCESS)
  {
    MMCLIENT_LOG_MED("%s(): Sync send failed!\n", __func__);
    goto bail;
  }

  return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_register_network
===========================================================================*/
/*!
@brief
  Function to register to a particular network

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg *register_network_info - Information about the network to register to

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_register_network
(
  mmclient_nw_reg_hndl_t                  nw_reg_hndl,
  mmclient_nw_reg_register_network_info_t *register_network_info
)
{
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(register_network_info);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_get_operator
===========================================================================*/
/*!
@brief
  Function to get the current operator

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg *curr_operator - information about the current operator will be
                      filled here

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_get_operator
(
  mmclient_nw_reg_hndl_t  nw_reg_hndl,
  mmclient_nw_reg_properties_t *curr_operator
)
{
  int i;
  int ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;

  if (NW_STUB)
  {
    curr_operator->mode = MMCLIENT_NW_REG_MODE_AUTO;
    curr_operator->status = MMCLIENT_NW_REG_STATUS_REGISTERED;
    curr_operator->lac = 42;
    curr_operator->cell_id = 42;
    curr_operator->technology = MMCLIENT_NW_REG_TECH_GSM;
    curr_operator->signal_strength= 42;

    strncpy(curr_operator->mcc, "405", MMCLIENT_MCC_LEN+1);
    strncpy(curr_operator->mnc, "874", MMCLIENT_MNC_LEN+1);
    strncpy(curr_operator->operator_name, "StubbeCurrOperator", MMCLIENT_OPERATOR_NAME_LEN+1);

    return MMCLIENT_SUCCESS;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
    if(mm_nw_reg_client_info[i].valid &&
       mm_nw_reg_client_info[i].st_hndl == nw_reg_hndl)
      break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    /*Error. No matching NW_REG handles to release*/
    return MMCLIENT_FAILURE;
  }
  else
  {
    dbus_client_state = mmclient_get_connection_state();
    if (!dbus_client_state)
    {
      MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
      goto bail;
    }

    conn = dbus_client_state->conn;
    if (!conn)
    {
      MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
      goto bail;
    }

    /* Get message object */
    message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_GET_OPERATOR_REQ, NULL);
    if(!message)
    {
      MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
      goto bail;
    }

    /* Prepare message reply */
    msg_hdr = mmclient_get_msg_hdr();
    msg_hdr->srvc_id = SRVC_ID_NW_REG;
    msg_hdr->msg_id = MSG_ID_NW_REG_GET_OPERATOR_REQ;
    msg_hdr->client_id = dbus_client_state->client_id;

    ret = mmclient_dbus_send_msg_sync(conn,
                                      message,
                                      msg_hdr,
                                      (void*)(mm_nw_reg_client_info[i].nw_reg_hndl),
                                      (void*) curr_operator);
  }

  if(ret != MM_SUCCESS)
  {
    MMCLIENT_LOG_MED("%s(): Sync send failed!\n", __func__);
    goto bail;
  }

  return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_scan_operators
===========================================================================*/
/*!
@brief
  Function to scan for all the available operators in the system

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg *operators - array which will be filled with operators information
@arg *num_operators - in/out param which is set to the size of the array

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_scan_operators
(
  mmclient_nw_reg_hndl_t       nw_reg_hndl,
  mmclient_nw_reg_properties_t *operators,
  size_t                       *num_operators
)
{
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(operators);
  VAR_UNUSED(num_operators);

  operators->mode = MMCLIENT_NW_REG_MODE_AUTO;
  operators->status = MMCLIENT_NW_REG_STATUS_REGISTERED;
  operators->lac = 42;
  operators->cell_id = 42;
  operators->technology = MMCLIENT_NW_REG_TECH_GSM;
  operators->signal_strength= 42;

  strncpy(operators->mcc, "405", MMCLIENT_MCC_LEN+1);
  strncpy(operators->mnc, "874", MMCLIENT_MNC_LEN+1);
  strncpy(operators->operator_name, "StubbedScanOperator", MMCLIENT_OPERATOR_NAME_LEN+1);

  *num_operators = 1;

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_get_radio_settings
===========================================================================*/
/*!
@brief
  Function to get radio settings

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg *radio_settings - current radio settings

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_get_radio_settings
(
  mmclient_nw_reg_hndl_t           nw_reg_hndl,
  mmclient_nw_reg_radio_settings_t *radio_settings
)
{
  int i;
  int ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;

  if (NW_STUB)
  {
    radio_settings->validity_mask = 0xF;
    radio_settings->tech_pref = MMCLIENT_NW_REG_TECH_PREF_ANY;
    radio_settings->gsm_band = MMCLIENT_NW_REG_GSM_BAND_ANY;
    radio_settings->umts_band = MMCLIENT_NW_REG_UMTS_BAND_ANY;

    return MMCLIENT_SUCCESS;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
    if(mm_nw_reg_client_info[i].valid &&
        mm_nw_reg_client_info[i].st_hndl == nw_reg_hndl)
       break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    /*Error. No matching NW_REG handles to release*/
    return MMCLIENT_FAILURE;
  }
  else
  {
    dbus_client_state = mmclient_get_connection_state();
    if (!dbus_client_state)
    {
      MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
      goto bail;
    }

    conn = dbus_client_state->conn;
    if (!conn)
    {
      MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
      goto bail;
    }

    /* Get message object */
    message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_GET_RADIO_SETTINGS_REQ, NULL);
    if(!message)
    {
      MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
      goto bail;
    }

    /* Prepare message reply */
    msg_hdr = mmclient_get_msg_hdr();
    msg_hdr->srvc_id = SRVC_ID_NW_REG;
    msg_hdr->msg_id = MSG_ID_NW_REG_GET_RADIO_SETTINGS_REQ;
    msg_hdr->client_id = dbus_client_state->client_id;

    ret = mmclient_dbus_send_msg_sync(conn,
                                      message,
                                      msg_hdr,
                                      (void*)(mm_nw_reg_client_info[i].nw_reg_hndl),
                                      (void*) radio_settings);
  }

  if(ret != MM_SUCCESS)
  {
    MMCLIENT_LOG_MED("%s(): Sync send failed!\n", __func__);
    goto bail;
  }

  return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_set_radio_settings
===========================================================================*/
/*!
@brief
  Function to get radio settings

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg *radio_settings - current radio settings

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_set_radio_settings
(
  mmclient_nw_reg_hndl_t            nw_reg_hndl,
  mmclient_nw_reg_radio_settings_t  *radio_settings
)
{
  int i;
  int ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;

  if (NW_STUB)
  {
    return MMCLIENT_SUCCESS;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
    if(mm_nw_reg_client_info[i].valid &&
       mm_nw_reg_client_info[i].st_hndl == nw_reg_hndl)
      break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    return MMCLIENT_FAILURE;
  }
  else
  {
    dbus_client_state = mmclient_get_connection_state();
    if (!dbus_client_state)
    {
      MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
      goto bail;
    }

    conn = dbus_client_state->conn;
    if (!conn)
    {
      MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
      goto bail;
    }

    /* Get message object */
    message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_NW_REG_GET_RADIO_SETTINGS_REQ, NULL);
    if(!message)
    {
      MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
      goto bail;
    }

    /* Prepare message reply */
    msg_hdr = mmclient_get_msg_hdr();
    msg_hdr->srvc_id = SRVC_ID_NW_REG;
    msg_hdr->msg_id = MSG_ID_NW_REG_SET_RADIO_SETTINGS_REQ;
    msg_hdr->client_id = dbus_client_state->client_id;

    ret = mmclient_dbus_send_msg_sync(conn,
                                      message,
                                      msg_hdr,
                                      (void*)(mm_nw_reg_client_info[i].nw_reg_hndl),
                                      (void*) radio_settings);
  }

  if(ret != MM_SUCCESS)
  {
    MMCLIENT_LOG_MED("%s(): Sync send failed!\n", __func__);
    goto bail;
  }

  return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_nw_reg_properties_hdlr
===========================================================================*/
/*!
@brief
  Function to call the registered callback function

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg nw_reg_properties - current radio settings

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_nw_reg_properties_hdlr
(
  char                           *nw_reg_hndl,
  mmclient_nw_reg_properties_t   nw_reg_properties
)
{
  int i;

  MMCLIENT_LOG_MED("%s(): In mmclient_nw_reg_properties_hdlr...\n", __func__);
  MMCLIENT_LOG_MED("%s(): status is %d\n", __func__, nw_reg_properties.status);

  if (nw_reg_hndl == NULL)
  {
    goto bail;
  }

  for(i = 0 ; i < MMCLIENT_MAX_NW_REG_CLIENT ; i++)
  {
    if(mm_nw_reg_client_info[i].valid &&
       (!strcmp(mm_nw_reg_client_info[i].nw_reg_hndl , nw_reg_hndl)))
      break;
  }

  if(i == MMCLIENT_MAX_NW_REG_CLIENT)
  {
    MMCLIENT_LOG_ERR("%s(): Error. No matching NW Reg handles to post evt!\n", __func__);
    goto bail;
  }
  else
  {
    if(mm_nw_reg_client_info[i].mmclient_cb_func)
    {
      MMCLIENT_LOG_MED("%s(): Calling client properties cb function\n", __func__);
      mm_nw_reg_client_info[i].mmclient_cb_func(&nw_reg_properties,
                                                 mm_nw_reg_client_info[i].user_data);
    }
    else
    {
      MMCLIENT_LOG_ERR("%s(): No cb function registered for nw reg properties ind!\n", __func__);
      goto bail;
    }
  }

  return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_attach_get_status
===========================================================================*/
/*!
@brief
  Function to get the current network attach status

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg attach_info - attach_info (out param)

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_attach_get_status
(
  mmclient_nad_hndl_t  nad_hndl,
  mmclient_attach_t    *attach_info
)
{
  int i,ret = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;

  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(attach_info);
  if ((NW_STUB_REG))
  {
    if (attach_info == NULL)
    {
      return MMCLIENT_FAILURE;
    }

    *attach_info = MMCLIENT_ATTACH;
    return MMCLIENT_SUCCESS;
  }

  dbus_client_state = mmclient_get_connection_state();
  if (!dbus_client_state)
  {
    MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
    goto bail;
  }

  conn = dbus_client_state->conn;
  if (!conn)
  {
    MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
    goto bail;
  }

  /* Get message object */
  message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_ATTACH_GET_STATUS_REQ, NULL);
  if(!message)
  {
    MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
    goto bail;
  }

  /* Prepare message header */
  msg_hdr = mmclient_get_msg_hdr();
  msg_hdr->srvc_id = SRVC_ID_NW_REG;
  msg_hdr->msg_id = MSG_ID_ATTACH_GET_STATUS_REQ;
  msg_hdr->client_id = dbus_client_state->client_id;

  ret = mmclient_dbus_send_msg_sync(conn,
                                    message,
                                    msg_hdr,
                                    (void*) nad_hndl,
                                    (void*) attach_info);

  if(ret != MM_SUCCESS)
  {
    MMCLIENT_LOG_MED("%s(): Sync send failed!\n", __func__);
    goto bail;
  }

  return MMCLIENT_SUCCESS;

bail:
  return MMCLIENT_FAILURE;
}

/*===========================================================================
  FUNCTION  mmclient_attach_set_status
===========================================================================*/
/*!
@brief
  Function to initiate network attach

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nw_reg_hndl - Network registration handle
@arg attach_info

@note
  Dependencies
    - mmclient_nw_reg_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_attach_set_attach
(
  mmclient_nad_hndl_t  nad_hndl,
  mmclient_attach_t    attach_info
)
{
  int i,ret = MM_FAILURE;
  int reti = MM_FAILURE;
  mmclient_dbus_state_t *dbus_client_state = NULL;
  mmclient_msg_hdr_t    *msg_hdr = NULL;
  DBusMessage           *message = NULL;
  DBusConnection        *conn = NULL;
  mmclient_attach_info_formatter_t attach_info_formatter;

  if ((NW_STUB_REG))
  {
    return MMCLIENT_SUCCESS;
  }

  dbus_client_state = mmclient_get_connection_state();
  if (!dbus_client_state)
  {
    MMCLIENT_LOG_ERR("%s(): could not get client object!\n", __func__);
    goto bail;
  }

  conn = dbus_client_state->conn;
  if (!conn)
  {
    MMCLIENT_LOG_ERR("%s(): connection ID is invalid!", __func__);
    goto bail;
  }

  /* Get message object */
  message = mmclient_dbus_get_msg(TYPE_REQUEST, MSG_ID_ATTACH_SET_ATTACH_REQ, NULL);
  if(!message)
  {
    MMCLIENT_LOG_ERR("%s(): failed to get request message object!\n", __func__);
    goto bail;
  }

  /* Prepare message header */
  msg_hdr = mmclient_get_msg_hdr();
  msg_hdr->srvc_id = SRVC_ID_NW_REG;
  msg_hdr->msg_id = MSG_ID_ATTACH_SET_ATTACH_REQ;
  msg_hdr->client_id = dbus_client_state->client_id;

  /* Todo: need to free this */
  attach_info_formatter.nad_hndl = (char*) malloc(sizeof(char) * MMCLIENT_MAX_NAD_HNDL_LEN);

  strncpy(attach_info_formatter.nad_hndl,
          nad_hndl,
          MMCLIENT_MAX_NAD_HNDL_LEN);
  attach_info_formatter.attach_info = attach_info;

  ret = mmclient_dbus_send_msg_sync(conn,
                                    message,
                                    msg_hdr,
                                    (void*) &attach_info_formatter,
                                    (void*) &reti);

  if(ret == MM_SUCCESS)
  {
    MMCLIENT_LOG_MED("%s(): Sync send succeeded!\n", __func__);
    if(reti == MM_SUCCESS)
    {
      MMCLIENT_LOG_MED("%s(): Attach/Detach succeeded!\n", __func__);
      return MMCLIENT_SUCCESS;
    }
  }

bail:
  return MMCLIENT_FAILURE;
}

#endif /* FEATURE_DATAOSS_TARGET_MCTM */
