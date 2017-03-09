/******************************************************************************

                        M M _ C L I E N T . C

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
#include "mmclient.h"
#include "mmclient_util.h"
#include "mmclient_dbus.h"

#define VAR_UNUSED(X) (void)(X)

/* External cleanup functions*/
extern mmclient_status_t mmclient_nad_cleanup_state(void);

/*===========================================================================
  FUNCTION  mmclient_data_get_srvc_hndl
===========================================================================*/
/*!
@brief
  Used to get data service handle. This handle can be used by the caller
  to exercise data service functionalities. The data handle will be tied
  to the specified NAD handle. The user needs to pass in a callback
  function in order to receive notifications about the call state
  ex. connection, disconnected etc

@return
  mmclient_data_hndl_t reference

@arg nad_hndl - NAD handle
@arg cb - Callback function to return events related to call state
@arg user_data - any information the client wants to pass along

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_data_hndl_t mmclient_data_get_srvc_hndl
(
  mmclient_nad_hndl_t      nad_hndl,
  mmclient_data_cb_func_t  cb,
  void                     *user_data
)
{
  char *data_hndl = "data_hndlX";

  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(cb);
  VAR_UNUSED(user_data);

  return (mmclient_data_hndl_t) data_hndl;
}

/*===========================================================================
  FUNCTION  mmclient_data_start_call
===========================================================================*/
/*!
@brief
  Used to trigger a data call. The data handle would be tied to a specific
  NAD so the call also will be brought up on that specific NAD. The caller
  will pass in the call parameters on which the call needs to be brought up

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg data_hndl - Data call handle
@arg call_params - call parameters

@note
  Dependencies
    - mmclient_data_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_data_start_call
(
  mmclient_data_hndl_t   data_hndl,
  mmclient_call_params_t *call_params
)
{
  VAR_UNUSED(data_hndl);
  VAR_UNUSED(call_params);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_data_stop_call
===========================================================================*/
/*!
@brief
  This function can be used to stop a data call

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg data_hndl - Data call handle

@note
  Dependencies
    - mmclient_data_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_data_stop_call
(
  mmclient_data_hndl_t data_hndl
)
{
  VAR_UNUSED(data_hndl);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_data_get_call_info
===========================================================================*/
/*!
@brief
  Function used for querying the call information

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg data_hndl - Data call handle
@arg *call_info - call information

@note
  Dependencies
    - mmclient_data_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_data_get_call_info
(
  mmclient_data_hndl_t data_hndl,
  mmclient_call_info_t *call_info
)
{
  VAR_UNUSED(data_hndl);
  VAR_UNUSED(call_info);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_data_release_srvc_hndl
===========================================================================*/
/*!
@brief
  Function used to release the data service handle

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg data_hndl - Data call handle

@note
  Dependencies
    - mmclient_data_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_data_release_srvc_hndl
(
  mmclient_data_hndl_t data_hndl
)
{
  VAR_UNUSED(data_hndl);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_data_get_call_end_reason
===========================================================================*/
/*!
@brief
  Function used to query call end information

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg data_hndl - Data call handle
@arg ce - out param for passing call end reason information

@note
  Dependencies
    - mmclient_data_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_data_get_call_end_reason
(
  mmclient_data_hndl_t       data_hndl,
  mmclient_call_end_reason_t *ce
)
{
  VAR_UNUSED(data_hndl);
  VAR_UNUSED(ce);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_data_get_current_bearer_tech
===========================================================================*/
/*!
@brief
  Function used to query current bearer technology

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg data_hndl - Data call handle
@arg bt - out param for passing bearer tech information

@note
  Dependencies
    - mmclient_data_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_data_get_current_bearer_tech
(
  mmclient_data_hndl_t        data_hndl,
  mmclient_data_bearer_tech_t *bt
)
{
  VAR_UNUSED(data_hndl);
  VAR_UNUSED(bt);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_profile_query
===========================================================================*/
/*!
@brief
  Function used to lookup a modem profile based on provided parameters

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nad_hndl - NAD handle
@arg *profile_params - Profile parameters that will be used in the
                       lookup
@arg *prof_num - Profile number if found

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_profile_query
(
  mmclient_nad_hndl_t       nad_hndl,
  mmclient_profile_params_t *profile_params,
  mmclient_profile_id_t     *prof_num
)
{
  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(profile_params);
  VAR_UNUSED(prof_num);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_profile_create
===========================================================================*/
/*!
@brief
  Function used to create a modem profile

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nad_hndl - NAD handle
@arg *profile_params - Profile parameters that will be used in creation
@arg *prof_num - Profile number if created successfully

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_profile_create
(
  mmclient_nad_hndl_t        nad_hndl,
  mmclient_profile_params_t  *profile_params,
  mmclient_profile_id_t      *prof_num
)
{
  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(profile_params);
  VAR_UNUSED(prof_num);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_profile_delete
===========================================================================*/
/*!
@brief
  Function used to delete a modem profile

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nad_hndl - NAD handle
@arg *prof_num - Profile number to be deleted

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_profile_delete
(
  mmclient_nad_hndl_t    nad_hndl,
  mmclient_profile_id_t  prof_num
)
{
  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(prof_num);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_profile_modify
===========================================================================*/
/*!
@brief
  Function used to modify an existing profile

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nad_hndl - NAD handle
@arg *prof_num - Profile number to modify
@arg *new_profile_params - new profile parameters

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_profile_modify
(
  mmclient_nad_hndl_t        nad_hndl,
  mmclient_profile_id_t      prof_num,
  mmclient_profile_params_t  *new_profile_params
)
{
  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(prof_num);
  VAR_UNUSED(new_profile_params);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_profile_set_initial_attach
===========================================================================*/
/*!
@brief
  Function used to set initial attach profile

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg nad_hndl - NAD handle
@arg *prof_num - Profile num used for initial attach

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_profile_set_initial_attach
(
  mmclient_nad_hndl_t    nad_hndl,
  mmclient_profile_id_t  prof_num
)
{
  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(prof_num);
  
  return MMCLIENT_SUCCESS;
}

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
  char *nw_reg_hndl = "nw_reg_hndlX";

  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(user_data);

  return (mmclient_nw_reg_hndl_t) nw_reg_hndl;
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
  VAR_UNUSED(nw_reg_hndl);

  return MMCLIENT_SUCCESS;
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
  mmclinet_nw_reg_validity_mask_t validity_mask,
  void*                           user_data
)
{
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(cb_fn);
  VAR_UNUSED(validity_mask);
  VAR_UNUSED(user_data);

  return MMCLIENT_SUCCESS;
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
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(nw_reg_properties);

  return MMCLIENT_SUCCESS;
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
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(curr_operator);

  return MMCLIENT_SUCCESS;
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
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(radio_settings);

  return MMCLIENT_SUCCESS;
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
  VAR_UNUSED(nw_reg_hndl);
  VAR_UNUSED(radio_settings);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_get_srvc_hndl
===========================================================================*/
/*!
@brief
  Function to get handle for SIM service

@return
  mmclient_sim_hndl_t reference

@arg nad_hndl - NAD handle
@arg cb - callback function to receive indication about SIM status
@arg *user_data - any information the caller wants to pass through

@note
  Dependencies
    - mmclient_get_nad_handle() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_sim_hndl_t mmclient_sim_get_srvc_hndl
(
  mmclient_nad_hndl_t      nad_hndl,
  mmclient_sim_cb_func_t   cb,
  void                     *user_data
)
{
  char *sim_hndl = "sim_hndlX";

  VAR_UNUSED(nad_hndl);
  VAR_UNUSED(cb);
  VAR_UNUSED(user_data);
  
  return (mmclient_sim_hndl_t) sim_hndl;
}

/*===========================================================================
  FUNCTION  mmclient_sim_release_srvc_hndl
===========================================================================*/
/*!
@brief
  Function to release SIM service handle

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_release_srvc_hndl
(
   mmclient_sim_hndl_t sim_hndl
)
{
  VAR_UNUSED(sim_hndl);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_enter_pin
===========================================================================*/
/*!
@brief
  Function to enter SIM pin

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle
@arg *enter_pin_info - Information about SIM pin

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_enter_pin
(
  mmclient_sim_hndl_t           sim_hndl,
  mmclient_sim_enter_pin_info_t *enter_pin_info
)
{
  VAR_UNUSED(sim_hndl);
  VAR_UNUSED(enter_pin_info);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_change_pin
===========================================================================*/
/*!
@brief
  Function to change the PIN

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle
@arg *change_pin_info - New PIN information

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_change_pin
(
  mmclient_sim_hndl_t            sim_hndl,
  mmclient_sim_change_pin_info_t *change_pin_info
)
{
  VAR_UNUSED(sim_hndl);
  VAR_UNUSED(change_pin_info);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_reset_pin
===========================================================================*/
/*!
@brief
  Function to reset SIM pin

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle
@arg *reset_pin_info - New PIN information

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_reset_pin
(
  mmclient_sim_hndl_t           sim_hndl,
  mmclient_sim_reset_pin_info_t *reset_pin_info
)
{
  VAR_UNUSED(sim_hndl);
  VAR_UNUSED(reset_pin_info);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_set_pin_protection
===========================================================================*/
/*!
@brief
  Function to set PIN protection

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle
@arg *lock_pin_info - PIN information

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_set_pin_protection
(
  mmclient_sim_hndl_t          sim_hndl,
  mmclient_sim_lock_pin_info_t *lock_pin_info
)
{
  VAR_UNUSED(sim_hndl);
  VAR_UNUSED(lock_pin_info);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_get_properties
===========================================================================*/
/*!
@brief
  Function to get SIM properties

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle
@arg *sim_properties - SIM properties

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_get_properties
(
  mmclient_sim_hndl_t sim_hndl,
  mmclient_sim_properties_t *sim_properties
)
{
  VAR_UNUSED(sim_hndl);
  VAR_UNUSED(sim_properties);

  return MMCLIENT_SUCCESS;
}

/*===========================================================================
  FUNCTION  mmclient_sim_register_ind
===========================================================================*/
/*!
@brief
  Function to register for SIM related indications

@return
  MMCLIENT_SUCCESS
  MMCLIENT_FAILURE

@arg sim_hndl - SIM service handle
@arg cb_fn - callback function to listen for SIM related indications
@arg validity_mask - bitmask to identify the indications caller is
                     interested in
@arg user_data - Any information user wants to pass

@note
  Dependencies
    - mmclient_sim_get_srvc_hndl() should have been called

  Side-effects
    - None
*/
/*=========================================================================*/
mmclient_status_t mmclient_sim_register_ind
(
  mmclient_sim_hndl_t                     sim_hndl,
  mmclient_sim_ind_cb_fn_t                cb_fn,
  mmclient_sim_properties_validity_mask_t validity_mask,
  void*                                   user_data
)
{
  VAR_UNUSED(sim_hndl);
  VAR_UNUSED(cb_fn);
  VAR_UNUSED(validity_mask);
  VAR_UNUSED(user_data);

  return MMCLIENT_SUCCESS;
}

/*=================================================================================
  FUNCTION: mmclient_init
=================================================================================*/
/*!
@brief
  Initialize client library
*/
/*===============================================================================*/
mmclient_status_t mmclient_init(void)
{
  mmclient_status_t rc = MMCLIENT_FAILURE;

  /* Open log file
     TODO: Make the log file as a circular buffer to save on
     device memory */
  log_to_file = TRUE;
  logging_fd = fopen(LOG_FILE_LOCATION, "w+");
  if (!logging_fd)
  {
    MMCLIENT_LOG_ERR("%s(): failed to open log file! Using stdout instead\n", __func__);
    logging_fd = stdout;
  }

  /* Initialize DBus IPC connection */
  rc = mmclient_dbus_init();
  if (MMCLIENT_SUCCESS != rc)
  {
    goto bail;
  }

  rc = MMCLIENT_SUCCESS;

  /* Register atexit handler for cleaning up any resources */
  atexit(mmclient_deinit);

bail:
  return rc;
}

/*=================================================================================
  FUNCTION: mmclient_deinit
=================================================================================*/
/*!
@brief
  Cleanup library resources
*/
/*===============================================================================*/
void mmclient_deinit(void)
{
  (void) mmclient_nad_cleanup_state();
  (void) mmclient_dbus_deinit();

  /* Close the logging file */
  if (log_to_file == TRUE)
  {
    if (logging_fd)
    {
      fclose(logging_fd);
    }

    log_to_file = FALSE;
  }
}

#endif /* FEATURE_DATAOSS_TARGET_MCTM */
