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
