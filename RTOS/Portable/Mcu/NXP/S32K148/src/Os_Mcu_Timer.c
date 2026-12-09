/*******************************************************************************
**                                                                            **
** Copyright (C) iSOFT   (2023)                                               **
**                                                                            **
** All rights reserved.                                                       **
**                                                                            **
** This document contains proprietary information belonging to iSOFT.         **
** Passing on and copying of this document, and communication                 **
** of its contents is not permitted without prior written authorization.      **
**                                                                            **
********************************************************************************
**                                                                            **
**  FILENAME    : Os_Mcu_Timer.c                                              **
**                                                                            **
**  Created on  :                                                             **
**  Author      : i-soft-os                                                   **
**  Vendor      :                                                             **
**  DESCRIPTION : functions related to the processor timers                   **
**                                                                            **
**  SPECIFICATION(S) :   AUTOSAR classic Platform R23                         **
**  Version :   AUTOSAR classic Platform R23--Function Safety                 **
**                                                                            **
*******************************************************************************/

/*=======[I N C L U D E S]====================================================*/

#include "Os_Mcu_Timer.h"
#include "Os_Arch_Irq.h"
#include "Os_CfgData.h"

/*=======[M A C R O S]=======================================================*/

/*=======[E X T E R N A L   D A T A]=========================================*/

/*=======[I N T E R N A L   D A T A]=========================================*/
#define OS_START_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
static Os_MonitorTimerType Os_MonitorTimer[OS_AUTOSAR_CORES];
#define OS_STOP_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
typedef struct
{
    /* CVAL reference captured at the last read / (re)load of the channel. */
    volatile uint32 LastValue;
    /* Elapsed time latched but not yet consumed by Os_Hal_TpGetTimePass(). */
    volatile uint64 Elapsed;

    volatile boolean ExpiryAccounted;
} Os_Mcu_TpTimerType;

#define OS_START_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
static Os_Mcu_TpTimerType Os_Mcu_TpTimer[OS_AUTOSAR_CORES];
#define OS_STOP_SEC_VAR_CLEARED_GLOBAL_UNSPECIFIED
#include "Os_MemMap.h"
#endif

/*=======[F U N C T I O N   I M P L E M E N T A T I O N S]===================*/

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/*****************************************************************************/
/*
 * Brief                <init LPIT Mode>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <None>
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <Os_Hal_InitCPU>
 */
/*****************************************************************************/
void Os_Arch_InitTmProtTimer(CoreIdType CoreId)
{
    switch (CoreId)
    {
#if (TRUE == CFG_TIMING_PROTECTION_ENABLE_CORE0)
    case 0:
        LPIT0->MCR |= LPIT_MCR_M_CEN_MASK;

        OS_ASM("NOP");
        OS_ASM("NOP");
        OS_ASM("NOP");
        OS_ASM("NOP");

        LPIT0->CLRTEN = LPIT_CLRTEN_CLR_T_EN_MASK(OS_TP_LPIT_CHANNEL);

        LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].TCTRL = LPIT_TCTRL_TRG_SRC_MASK;

        LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].TVAL = OS_HAL_TP_MAX_INCREMENT_VALUE;
        /* Clear any pending flag, then enable the channel interrupt. */
        LPIT0->MSR = LPIT_MSR_TIFn_MASK(OS_TP_LPIT_CHANNEL);
        LPIT0->MIER |= LPIT_MIER_TIEn_MASK(OS_TP_LPIT_CHANNEL);
        /* Start the down counter, the T_EN rising edge loads TVAL. */
        Os_Mcu_TpTimer[CoreId].LastValue       = LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].CVAL;
        Os_Mcu_TpTimer[CoreId].Elapsed         = 0U;
        Os_Mcu_TpTimer[CoreId].ExpiryAccounted = FALSE;

        break;
#endif
        /*add comments to pass QAC.*/
    default:
        /* Nothing to do. */
        break;
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Time protection clear timer interrupt flag and settle
 *                        the elapsed time of the finished interval>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * param[in]            <None>
 * param[out]           <None>
 * param[in/out]        <None>
 * return               <None>
 * CallByAPI            <Os_ISR_OsIsrTimingProtCore_0_Handler0>
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
void Os_Hal_ClearTmProtTimer(Os_CoreIdType coreId)
/* PRQA S 1532 -- */
{
    if (0U != (LPIT0->MSR & LPIT_MSR_TIFn_MASK(OS_TP_LPIT_CHANNEL)))
    {
        if (FALSE == Os_Mcu_TpTimer[coreId].ExpiryAccounted)
        {
            Os_Mcu_TpTimer[coreId].Elapsed   += (uint64)Os_Mcu_TpTimer[coreId].LastValue;
            Os_Mcu_TpTimer[coreId].LastValue  = LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].TVAL;
        }
        Os_Mcu_TpTimer[coreId].ExpiryAccounted = FALSE;

        LPIT0->MSR = LPIT_MSR_TIFn_MASK(OS_TP_LPIT_CHANNEL);
    }
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Time protection get time pass, since last read>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * param[in]            <None>
 * param[out]           <None>
 * param[in/out]        <None>
 * return               <None>
 * CallByAPI            <Os_Hal_InitCPU>
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
uint64 Os_Hal_TpGetTimePass(Os_CoreIdType coreId)
/* PRQA S 1532 -- */
{
    uint64 TimePass;
    uint32 CurValue;
    uint32 MsrValue;
    uint32 Period;

    MsrValue = LPIT0->MSR;
    CurValue = LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].CVAL;
    Period   = LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].TVAL;

    if (CurValue > Os_Mcu_TpTimer[coreId].LastValue)
    {
        /* Wrap by value: the counter was reloaded above the reference,
         * one full period has passed. */
        TimePass = (uint64)Period + (uint64)Os_Mcu_TpTimer[coreId].LastValue - (uint64)CurValue;
        Os_Mcu_TpTimer[coreId].ExpiryAccounted = TRUE;
    }
    else if ((0U != (MsrValue & LPIT_MSR_TIFn_MASK(OS_TP_LPIT_CHANNEL))) &&
             (FALSE == Os_Mcu_TpTimer[coreId].ExpiryAccounted))
    {
        /* Wrap by flag: TIF pending and not yet folded. */
        TimePass = (uint64)Os_Mcu_TpTimer[coreId].LastValue + (uint64)Period - (uint64)CurValue;
        Os_Mcu_TpTimer[coreId].ExpiryAccounted = TRUE;
    }
    else
    {
        /* No wrap: only the partial distance travelled inside the running interval. */
        TimePass = (uint64)Os_Mcu_TpTimer[coreId].LastValue - (uint64)CurValue;
    }

    /* Add the time already latched by Os_Hal_ClearTmProtTimer() / settled by
     * Os_Hal_TpSetCompare(). */
    TimePass += Os_Mcu_TpTimer[coreId].Elapsed;

    Os_Mcu_TpTimer[coreId].LastValue = CurValue;
    Os_Mcu_TpTimer[coreId].Elapsed   = 0U;

    return TimePass;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Time protection set compare register>
 * Service ID   :       <None>
 * Sync/Async   :       <Synchronous>
 * Reentrancy           <Non Reentrant>
 * param[in]            <None>
 * param[out]           <None>
 * param[in/out]        <None>
 * return               <None>
 * CallByAPI            <Os_Hal_InitCPU>
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
void Os_Hal_TpSetCompare(Os_CoreIdType coreId, uint32 Increment)
/* PRQA S 1532 -- */
{
    uint32 CurValue;
    uint32 MsrValue;
    uint32 Period;

    if (0u == Increment)
    {
        Increment = 1u;
    }

    MsrValue = LPIT0->MSR;
    CurValue = LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].CVAL;
    Period   = LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].TVAL;

    /* Settle the elapsed time of the running interval before re-arming. */
    if (CurValue > Os_Mcu_TpTimer[coreId].LastValue)
    {
        /* Wrap by value: the counter was reloaded above the reference,
         * one full period has passed. */
        Os_Mcu_TpTimer[coreId].Elapsed += (uint64)Period + (uint64)Os_Mcu_TpTimer[coreId].LastValue - (uint64)CurValue;
    }
    else if ((0U != (MsrValue & LPIT_MSR_TIFn_MASK(OS_TP_LPIT_CHANNEL))) &&
             (FALSE == Os_Mcu_TpTimer[coreId].ExpiryAccounted))
    {
        /* Wrap by flag: TIF pending and not yet folded. */
        Os_Mcu_TpTimer[coreId].Elapsed += (uint64)Os_Mcu_TpTimer[coreId].LastValue + (uint64)Period - (uint64)CurValue;
    }
    else
    {
        /* No wrap: only the partial distance travelled inside the running interval. */
        Os_Mcu_TpTimer[coreId].Elapsed += (uint64)Os_Mcu_TpTimer[coreId].LastValue - (uint64)CurValue;
    }

    /* Stop the channel, load the new period, clear the pending flag and restart; */
    LPIT0->CLRTEN = LPIT_CLRTEN_CLR_T_EN_MASK(OS_TP_LPIT_CHANNEL);
    LPIT0->CHANNEL[OS_TP_LPIT_CHANNEL].TVAL = Increment;
    LPIT0->MSR = LPIT_MSR_TIFn_MASK(OS_TP_LPIT_CHANNEL);
    LPIT0->SETTEN = LPIT_SETTEN_SET_T_EN_MASK(OS_TP_LPIT_CHANNEL);

    Os_Mcu_TpTimer[coreId].LastValue       = Increment;
    Os_Mcu_TpTimer[coreId].ExpiryAccounted = FALSE;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#endif /* #if (TRUE == CFG_TIMING_PROTECTION_ENABLE) */ /* PRQA S 2053 */ /* MISRA Rule 18.8 */

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Initialize the monitor timer (DWT CYCCNT free-running, no interrupt)>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <coreId> Core identifier
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <None>
 * PreCondition         <None>
 * CallByAPI            <Os_Hal_InitCPU>
 * REQ ID               <None>
 */
/******************************************************************************/
void Os_Mcu_InitMonitorTimer(Os_CoreIdType coreId)
{
#if (TRUE == OS_MCU_MONITOR_TIMER_INIT_ENABLE)
    /* Order matters: DEMCR.TRCENA is the CoreSight global trace enable and has
     * to be set before CYCCNTENA, otherwise the counter enable never takes
     * effect. The DSB/ISB pair guarantees the DEMCR write has completed before
     * DWT_CTRL is written. Do not reorder. */
    OS_ARCH_REG32(OS_MCU_DEBUG_DEMCR_ADDR) |= OS_MCU_DEBUG_DEMCR_TRCENA;
    OS_ASM("DSB");
    OS_ASM("ISB");
    OS_ARCH_REG32(OS_MCU_DWT_CTRL_ADDR) |= OS_MCU_DWT_CTRL_CYCCNTENA;
    OS_ARCH_REG32(OS_MCU_DWT_CYCCNT_ADDR) = OS_NUM_0;

    Os_MonitorTimer[coreId].lastTicks = OS_NUM_0;
    Os_MonitorTimer[coreId].totalTicks = OS_NUM_0;
#else
    /* CYCCNT is already owned and running: take the current counter value as
     * baseline only. The counter is neither cleared nor enabled here, so the
     * time base becomes an offset of the owner's cycle count instead of a count
     * from OS start. */
    Os_MonitorTimer[coreId].lastTicks =
        (Os_TickType)OS_ARCH_REG32(OS_MCU_DWT_CYCCNT_ADDR);
    Os_MonitorTimer[coreId].totalTicks =
        (Os_TimerTickType)Os_MonitorTimer[coreId].lastTicks;
#endif
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#define OS_START_SEC_CODE
#include "Os_MemMap.h"
/******************************************************************************/
/*
 * Brief                <Get the extended 64-bit hardware timer ticks>
 * ServiceId            <None>
 * Sync/Async           <Synchronous>
 * Reentrancy           <Non Reentrant>
 * Param-Name[in]       <coreId> Core identifier
 * Param-Name[out]      <None>
 * Param-Name[in/out]   <None>
 * Return               <Os_TimerTickType> Monotonic 64-bit accumulated ticks of the monitor timer
 * PreCondition         <Os_Mcu_InitMonitorTimer has run; call interval < 32-bit CYCCNT wrap>
 * CallByAPI            <OSM monitor modules (Os_Osm_*)>
 * REQ ID               <None>
 */
/******************************************************************************/
/* PRQA S 1532 ++ */ /* VL_QAC_OneFunRef */
Os_TimerTickType Os_Hal_GetHwTimerTicks(Os_CoreIdType coreId)
/* PRQA S 1532 -- */
{
    Os_TimerTickType curTicks;
    uint32 tempTick;
    uint32 elapseTick;

    OS_HAL_DECLARE_CRITICAL();
    OS_HAL_ENTRY_CRITICAL();
    tempTick = OS_ARCH_REG32(OS_MCU_DWT_CYCCNT_ADDR);
    elapseTick = tempTick - Os_MonitorTimer[coreId].lastTicks;

    curTicks = Os_MonitorTimer[coreId].totalTicks + (Os_TimerTickType)elapseTick;
    Os_MonitorTimer[coreId].lastTicks = tempTick;
    Os_MonitorTimer[coreId].totalTicks = curTicks;
    OS_HAL_EXIT_CRITICAL();

    return curTicks;
}
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

/*=======[E N D   O F   F I L E]==============================================*/
