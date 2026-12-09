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
 **  @file               : Os_Arch_Timer.h
 **  @author             : i-soft-os
 **  @date               : 2025/12/12
 **  @vendor             : isoft
 **  @description        : Arch header file for Arch trap handle
 **
 ***********************************************************************************************************************/

/* Peripheral Timer Used, Not realized here, move to Os_Mcu_Timer.c for more inforamtion */

#ifndef OS_MCU_TIMER_H
#define OS_MCU_TIMER_H

/*=======[I N C L U D E S]====================================================*/

#include "Os_Arch_Define.h"
#include "Os_Types.h"
#include "Os_Arch_Processor.h"
#include "Os_Cfg.h"

/*=======[M A C R O S]========================================================*/

/* ================================================
* Functional Macro Defination Provided to Kernel *
================================================ */

/* 1s = 1,000,000,000ns */
#define OS_NS_PER_SEC                        (1000000000ULL)

/* System Timer counter value per 1 ms */
#define OS_HAL_SYSTEM_TIMER_REG_PER_MS_VALUE CFG_REG_OSTIMER_VALUE_CORE0

/* Hardware Tick to ns */
#define OS_HAL_HWTICKS2NS(ticks)             (((uint64)(ticks) * OS_NS_PER_SEC) / CFG_SYSTEM_TIMER_FREQ)

/* DWT CYCCNT counts core clock cycles, the same source that drives the SysTick
 * programmed by Os_Arch_InitSysTimer() (SYST_CSR.CLKSOURCE = 1). Monitor ticks
 * and system timer ticks therefore advance at the same rate, so the ms->ticks
 * conversion below and the OS_HAL_HWTICKS2NS() conversion above both hold for
 * monitor ticks unchanged, with no separate frequency constant needed. */
/* Monitor Timer counter ownership.
 * TRUE : the OS owns DWT CYCCNT - it is enabled, cleared and used as the OSM
 *        time base.
 * FALSE: CYCCNT is already owned and running (application or debugger); the OS
 *        only adopts the current counter value as baseline and leaves the
 *        counter untouched. */
#define OS_MCU_MONITOR_TIMER_INIT_ENABLE     (TRUE)
#define OS_MCU_DEBUG_DEMCR_ADDR              (0xE000EDFCU) /* bit24 TRCENA */
#define OS_MCU_DWT_CTRL_ADDR                 (0xE0001000U) /* bit0 CYCCNTENA, bit25 NOCYCCNT (RO) */
#define OS_MCU_DWT_CYCCNT_ADDR               (0xE0001004U) /* 32-bit free-running cycle counter */

#define OS_MCU_DEBUG_DEMCR_TRCENA            (OS_1BIT_MASK << OS_NUM_24)
#define OS_MCU_DWT_CTRL_CYCCNTENA            (OS_1BIT_MASK << OS_NUM_0)

/* Monitor Timer counter value per 1 ms */
#define OS_HAL_HWTIMER_MS_TO_TICKS           (CFG_SYSTEM_TIMER_FREQ / 1000U)

/* Tp Timer Max value allowed */
#define OS_HAL_TP_MAX_INCREMENT_VALUE        (0xFFFFFFFFUL)

/* Timing protection timer channel of LPIT0. */
#define OS_TP_LPIT_CHANNEL                    (1U)

/** Peripheral LPIT0 base address */
#define LPIT0_BASE                               (0x40037000u)
/** Peripheral LPIT0 base pointer */
#define LPIT0                                    ((LPIT_Type *)LPIT0_BASE)

/* PCC - Peripheral instance base addresses */
/** Peripheral PCC base address */
#define PCC_BASE                                 (0x40065000u)
/** Peripheral PCC base pointer */
#define PCC                                      ((PCC_Type *)PCC_BASE)

#define PCC_LPIT_INDEX                           (55)
#define PCC_PCCn_CGC_MASK                        (0x40000000U)
#define PCC_PCCn_PCS_MASK                        (0x7000000U)
#define PCC_PCCn_PCS_SHIFT                       (24U)
#define PCC_PCCn_PCS_WIDTH                       (3U)
#define PCC_PCCn_PCS(x)                          (((uint32)(((uint32)(x)) << PCC_PCCn_PCS_SHIFT)) & PCC_PCCn_PCS_MASK)

/* LPIT Module Control Register (MCR, offset 0x8) */
#define LPIT_MCR_M_CEN_MASK                      (0x1U)
#define LPIT_MCR_SW_RST_MASK                     (0x2U)
#define LPIT_MCR_DOZE_EN_MASK                    (0x4U)
#define LPIT_MCR_DBG_EN_MASK                     (0x8U)

#define LPIT_MSR_TIFn_MASK(n)                    ((uint32)((uint32)1U << (uint32)(n)))

#define LPIT_MIER_TIEn_MASK(n)                   ((uint32)((uint32)1U << (uint32)(n)))

#define LPIT_SETTEN_SET_T_EN_MASK(n)             ((uint32)((uint32)1U << (uint32)(n)))

#define LPIT_CLRTEN_CLR_T_EN_MASK(n)             ((uint32)((uint32)1U << (uint32)(n)))

/* LPIT Timer Control Register (TCTRLn, offset 0x28 + n*0x10) */
#define LPIT_TCTRL_T_EN_MASK                     (0x1U)
#define LPIT_TCTRL_CHAIN_MASK                    (0x2U)
#define LPIT_TCTRL_MODE_MASK                     (0xCU)
#define LPIT_TCTRL_MODE_SHIFT                    (2U)
#define LPIT_TCTRL_MODE(x)                       (((uint32)(((uint32)(x)) << LPIT_TCTRL_MODE_SHIFT)) & LPIT_TCTRL_MODE_MASK)
#define LPIT_TCTRL_TSOT_MASK                     (0x10000U)
#define LPIT_TCTRL_TSOI_MASK                     (0x20000U)
#define LPIT_TCTRL_TROT_MASK                     (0x40000U)
#define LPIT_TCTRL_TRG_SRC_MASK                  (0x800000U)

#define Os_TmProtFaultProc()

/*=======[T Y P E   D E F I N I T I O N S]====================================*/
typedef uint32 Os_Hal_TpType;

/** LPIT - Size of Registers Arrays */
#define LPIT_CHANNEL_COUNT                       4u

/** LPIT - Register Layout Typedef */
typedef struct {
  uint32 VERID;                               /**< Version ID, offset: 0x0 */
  uint32 PARAM;                               /**< Parameter, offset: 0x4 */
  uint32 MCR;                                 /**< Module Control, offset: 0x8 */
  uint32 MSR;                                 /**< Module Status, offset: 0xC */
  uint32 MIER;                                /**< Module Interrupt Enable, offset: 0x10 */
  uint32 SETTEN;                              /**< Set Timer Enable, offset: 0x14 */
  uint32 CLRTEN;                              /**< Clear Timer Enable, offset: 0x18 */
  uint8 RESERVED_0[4];                        /* offset: 0x1C */
  struct {                                    /* offset: 0x20, array step: 0x10 */
    uint32 TVAL;                              /**< Timer Value, array offset: 0x0 */
    uint32 CVAL;                              /**< Current Timer Value, array offset: 0x4 */
    uint32 TCTRL;                             /**< Timer Control, array offset: 0x8 */
    uint32 RESERVED_1;                        /* array offset: 0xC */
  } CHANNEL[LPIT_CHANNEL_COUNT];
} LPIT_Type;

/** PCC - Size of Registers Arrays */
#define PCC_PCCn_COUNT                           116u

/** PCC - Register Layout Typedef */
typedef struct {
   uint32 PCCn[PCC_PCCn_COUNT];              /**< PCC Reserved Register 0..PCC CMP0 Register, array offset: 0x0, array step: 0x4 */
} PCC_Type;
/*=======[I N T E R N A L   D A T A]==========================================*/

/*=======[E X T E R N A L   F U N C T I O N   D E C L A R A T I O N S]========*/
/* ============================
* Function Provided to Kernel *
============================ */

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
extern uint64 Os_Hal_TpGetTimePass(Os_CoreIdType CoreId);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
extern void Os_Hal_TpSetCompare(Os_CoreIdType CoreId, uint32 Increment);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
extern void Os_Hal_ClearTmProtTimer(Os_CoreIdType CoreId);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#endif

/* ====================
* Function Local Used *
==================== */

#if (TRUE == CFG_TIMING_PROTECTION_ENABLE)
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
extern void Os_Arch_InitTmProtTimer(Os_CoreIdType CoreId);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"
#endif /* TRUE == CFG_TIMING_PROTECTION_ENABLE */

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
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
extern void Os_Mcu_InitMonitorTimer(Os_CoreIdType coreId);
#define OS_STOP_SEC_CODE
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
#define OS_START_SEC_CODE
#include "Os_MemMap.h"
extern Os_TimerTickType Os_Hal_GetHwTimerTicks(Os_CoreIdType coreId);
#define OS_STOP_SEC_CODE
#include "Os_MemMap.h"

#endif /* OS_MCU_TIMER_H */

/*=======[E N D   O F   F I L E]==============================================*/
