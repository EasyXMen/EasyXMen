/**
 * Copyright (C) 2008-2026 isoft Infrastructure Software Co., Ltd.
 * SPDX-License-Identifier: LGPL-2.1-only-with-exception
 *
 * This library is free software; you can redistribute it and/or modify it under the terms of the
 * GNU Lesser General Public License as published by the Free Software Foundation; version 2.1.
 * This library is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Lesser General Public License for more details.
 * You should have received a copy of the GNU Lesser General Public License along with this library;
 * if not, write to the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 * or see <https://www.gnu.org/licenses/>.
 */
/*
 ************************************************************************************************************************
 **
 **  @file               : Os_Osm_EventMonitor.c
 **  @author             : i-soft-os
 **  @date               : 2025/12/15
 **  @vendor             : isoft
 **  @description        : Os source file for EventMonitor API implementations
 **
 ***********************************************************************************************************************/

/* =================================================== inclusions =================================================== */
#include "Os_Hal_Define.h"
#include "Os_Monitor.h"
#include "Os_Osm_EventMonitor.h"
#include "Os_Event.h"
#include "Os_Hook.h"
#include "Os_Extend.h"
#include "Os_Kernel.h"

/* ===================================================== macros ===================================================== */

/* ========================================== external function definitions ========================================= */
#if (TRUE == CFG_EVENT_RESPONSE_TIME_MONITOR) /* PRQA S 3332 */ /* VL_Os_3332 */
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/**
 * Initialize the event monitor module.
 */
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
void Os_InitMonitorEvent(Os_TaskType TaskID)
/* PRQA S 1532 -- */
{
    Os_EventMonitor[TaskID].eventStartResponseTime = 0ULL;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#endif

#if (TRUE == CFG_EVENT_RESPONSE_TIME_MONITOR) /* PRQA S 3332 */ /* VL_Os_3332 */
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/**
 * Gets the end time for monitoring event response time.
 */
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
void Os_MonitorEventEndTime(Os_TaskType TaskID)
/* PRQA S 1532 -- */
{
    OS_HAL_DECLARE_CRITICAL();
    OS_HAL_ENTRY_CRITICAL();

    /* PRQA S 3442 ++ */ /* VL_Os_3442 */
    if ((boolean)TRUE == Os_EventMonitor[TaskID].eventSetFlag)
    {
        Os_TimerTickType diffTime =
            Os_Hal_GetHwTimerTicks(Os_GetCoreIdLocal()) - Os_EventMonitor[TaskID].eventStartResponseTime;
    /* PRQA S 3442 -- */
        Os_EventMonitor[TaskID].eventSetFlag = FALSE;
        /* PRQA S 1258 ++ */ /* VL_Os_ConstToIntegral */
        if (diffTime > OS_US_TO_TICKS(CFG_EVENT_RESPONSE_TIME_LIMIT))
        /* PRQA S 1258 -- */
        {
            /* PRQA S 0404, 3345, 3442, 4461 ++ */ /* VL_Os_0404, VL_Os_3345, VL_Os_3442, VL_Os_4461 */
            OS_EVENT_RESPONSE_TIME_HOOK(
                /* PRQA S 0404, 3345, 3442, 4461 -- */
                TaskID,
                Os_EventMonitor[TaskID].eventMask,
                diffTime);
        }
    }
    else
    {
        /* ignore time recording */
    }

    OS_HAL_EXIT_CRITICAL();
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/**
 * Gets the start time for monitoring event response time.
 */
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
void Os_MonitorEventStartTime(Os_TaskType TaskID, Os_EventMaskType Mask)
/* PRQA S 1532 -- */
{
    OS_HAL_DECLARE_CRITICAL();
    OS_HAL_ENTRY_CRITICAL();

    /* PRQA S 3442 ++ */ /* VL_Os_3442 */
    if ((boolean)FALSE == Os_EventMonitor[TaskID].eventSetFlag)
    /* PRQA S 3442 -- */
    {
        Os_EventMonitor[TaskID].eventSetFlag           = TRUE;
        Os_EventMonitor[TaskID].eventStartResponseTime = Os_Hal_GetHwTimerTicks(Os_GetCoreIdLocal());
        Os_EventMonitor[TaskID].eventMask              = Mask;
    }
    else
    {
        /* ignore time recording */
    }

    OS_HAL_EXIT_CRITICAL();
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#endif
/*=======[E N D   O F   F I L E]==============================================*/
/* PRQA S 0553 EOF */ /* VL_QAC_UnUsedFiles */
