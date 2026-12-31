/*******************************************************************/
/*                                                                 */
/*                      ADOBE CONFIDENTIAL                         */
/*                   _ _ _ _ _ _ _ _ _ _ _ _ _                     */
/*                                                                 */
/* Copyright 2007-2023 Adobe Inc.                                  */
/* All Rights Reserved.                                            */
/*                                                                 */
/* NOTICE:  All information contained herein is, and remains the   */
/* property of Adobe Inc. and its suppliers, if                    */
/* any.  The intellectual and technical concepts contained         */
/* herein are proprietary to Adobe Inc. and its                    */
/* suppliers and may be covered by U.S. and Foreign Patents,       */
/* patents in process, and are protected by trade secret or        */
/* copyright law.  Dissemination of this information or            */
/* reproduction of this material is strictly forbidden unless      */
/* prior written permission is obtained from Adobe Inc.            */
/* Incorporated.                                                   */
/*                                                                 */
/*******************************************************************/

/*
	Skeleton.h
*/

#pragma once

#ifndef SKELETON_H
#define SKELETON_H

typedef unsigned char		u_char;
typedef unsigned short		u_short;
typedef unsigned short		u_int16;
typedef unsigned long		u_long;
typedef short int			int16;
#define PF_TABLE_BITS	12
#define PF_TABLE_SZ_16	4096

#define PF_DEEP_COLOR_AWARE 1	// make sure we get 16bpc pixels; 
								// AE_Effect.h checks for this.

#include "AEConfig.h"

#ifdef AE_OS_WIN
	typedef unsigned short PixelType;
	#include <Windows.h>
#endif

#include "entry.h"
#include "AE_Effect.h"
#include "AE_EffectCB.h"
#include "AE_Macros.h"
#include "Param_Utils.h"
#include "AE_EffectCBSuites.h"
#include "String_Utils.h"
#include "AE_GeneralPlug.h"
#include "AEFX_ChannelDepthTpl.h"
#include "AEGP_SuiteHandler.h"

#include "LiquidSpread_Strings.h"

/* Versioning information */

#define	MAJOR_VERSION	1
#define	MINOR_VERSION	2
#define	BUG_VERSION		0
#define	STAGE_VERSION	PF_Stage_DEVELOP
#define	BUILD_VERSION	1


/* Parameter defaults */

#define	SKELETON_GAIN_MIN		0
#define	SKELETON_GAIN_MAX		100
#define	SKELETON_GAIN_DFLT		10

#define MAX_CENTERS 5

enum {
	LIQUIDSPREAD_INPUT = 0,
	LIQUIDSPREAD_REVEAL_GLOBAL,
	LIQUIDSPREAD_SEED_GLOBAL,
	LIQUIDSPREAD_FLUIDITY,
	LIQUIDSPREAD_DETAIL,
	LIQUIDSPREAD_EDGE_SOFTNESS,
	LIQUIDSPREAD_OPACITY_GLOBAL,
	LIQUIDSPREAD_COLOR_A,
	LIQUIDSPREAD_COLOR_B,
	LIQUIDSPREAD_MODE,
	
	// Center 1
	LIQUIDSPREAD_CENTER_GROUP_START_1,
	LIQUIDSPREAD_ENABLED_1,
	LIQUIDSPREAD_CENTER_1,
	LIQUIDSPREAD_REVEAL_1,
	LIQUIDSPREAD_SEED_1,
	LIQUIDSPREAD_OPACITY_1,
	LIQUIDSPREAD_COLOR_1,
	LIQUIDSPREAD_CENTER_GROUP_END_1,
	
	// Center 2
	LIQUIDSPREAD_CENTER_GROUP_START_2,
	LIQUIDSPREAD_ENABLED_2,
	LIQUIDSPREAD_CENTER_2,
	LIQUIDSPREAD_REVEAL_2,
	LIQUIDSPREAD_SEED_2,
	LIQUIDSPREAD_OPACITY_2,
	LIQUIDSPREAD_COLOR_2,
	LIQUIDSPREAD_CENTER_GROUP_END_2,

	// Center 3
	LIQUIDSPREAD_CENTER_GROUP_START_3,
	LIQUIDSPREAD_ENABLED_3,
	LIQUIDSPREAD_CENTER_3,
	LIQUIDSPREAD_REVEAL_3,
	LIQUIDSPREAD_SEED_3,
	LIQUIDSPREAD_OPACITY_3,
	LIQUIDSPREAD_COLOR_3,
	LIQUIDSPREAD_CENTER_GROUP_END_3,

	// Center 4
	LIQUIDSPREAD_CENTER_GROUP_START_4,
	LIQUIDSPREAD_ENABLED_4,
	LIQUIDSPREAD_CENTER_4,
	LIQUIDSPREAD_REVEAL_4,
	LIQUIDSPREAD_SEED_4,
	LIQUIDSPREAD_OPACITY_4,
	LIQUIDSPREAD_COLOR_4,
	LIQUIDSPREAD_CENTER_GROUP_END_4,

	// Center 5
	LIQUIDSPREAD_CENTER_GROUP_START_5,
	LIQUIDSPREAD_ENABLED_5,
	LIQUIDSPREAD_CENTER_5,
	LIQUIDSPREAD_REVEAL_5,
	LIQUIDSPREAD_SEED_5,
	LIQUIDSPREAD_OPACITY_5,
	LIQUIDSPREAD_COLOR_5,
	LIQUIDSPREAD_CENTER_GROUP_END_5,

	LIQUIDSPREAD_NUM_PARAMS
};

enum {
	SEED_DISK_ID = 1,
	REVEAL_DISK_ID,
	FLUIDITY_DISK_ID,
	DETAIL_DISK_ID,
	EDGE_SOFTNESS_DISK_ID,
	COLOR_A_DISK_ID,
	COLOR_B_DISK_ID,
	CENTER_DISK_ID,
	OPACITY_GLOBAL_DISK_ID,
	MODE_DISK_ID,
	
	// 各センターグループのディスクID
	CENTER_GROUP_OFFSET = 100,
	CENTER_GROUP_SPACE  = 10,

	CENTER_1_DISK_ID = CENTER_GROUP_OFFSET + 1,
	REVEAL_1_DISK_ID,
	SEED_1_DISK_ID,
	ENABLED_1_DISK_ID,
	OPACITY_1_DISK_ID,
	COLOR_1_DISK_ID,
	
	CENTER_2_DISK_ID = CENTER_GROUP_OFFSET + CENTER_GROUP_SPACE + 1,
	REVEAL_2_DISK_ID,
	SEED_2_DISK_ID,
	ENABLED_2_DISK_ID,
	OPACITY_2_DISK_ID,
	COLOR_2_DISK_ID,

	CENTER_3_DISK_ID = CENTER_GROUP_OFFSET + (CENTER_GROUP_SPACE * 2) + 1,
	REVEAL_3_DISK_ID,
	SEED_3_DISK_ID,
	ENABLED_3_DISK_ID,
	OPACITY_3_DISK_ID,
	COLOR_3_DISK_ID,

	CENTER_4_DISK_ID = CENTER_GROUP_OFFSET + (CENTER_GROUP_SPACE * 3) + 1,
	REVEAL_4_DISK_ID,
	SEED_4_DISK_ID,
	ENABLED_4_DISK_ID,
	OPACITY_4_DISK_ID,
	COLOR_4_DISK_ID,

	CENTER_5_DISK_ID = CENTER_GROUP_OFFSET + (CENTER_GROUP_SPACE * 4) + 1,
	REVEAL_5_DISK_ID,
	SEED_5_DISK_ID,
	ENABLED_5_DISK_ID,
	OPACITY_5_DISK_ID,
	COLOR_5_DISK_ID
};

typedef struct CenterInfo {
	PF_Point	center;
	PF_FpLong	reveal;
	PF_FpLong	seed;
	PF_Boolean	enabled;
	PF_Pixel	color;
	PF_FpLong	opacity;
} CenterInfo;

typedef struct LiquidSpreadInfo {
	PF_FpLong	fluidity;
	PF_FpLong	detail;
	PF_FpLong	edge_softness;
	PF_Pixel	colorA;
	PF_Pixel	colorB;
	PF_FpLong	global_opacity;
	A_long		mode;
	A_long		width;
	A_long		height;
	
	A_long		num_active_centers;
	CenterInfo	centers[MAX_CENTERS];
} LiquidSpreadInfo;


extern "C" {

	DllExport
	PF_Err
	EffectMain(
		PF_Cmd			cmd,
		PF_InData		*in_data,
		PF_OutData		*out_data,
		PF_ParamDef		*params[],
		PF_LayerDef		*output,
		void			*extra);

}

#endif // SKELETON_H