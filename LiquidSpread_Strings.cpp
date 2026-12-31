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

#include "LiquidSpread.h"

typedef struct {
	A_u_long	index;
	A_char		str[256];
} TableString;



TableString		g_strs[StrID_NUMTYPES] = {
	{StrID_NONE,					""},
	{StrID_Name,					"RYM Fluid Mask"},
	{StrID_Description,				"Organic fluid transition mask."},
	{StrID_Seed_Param_Name,			"Seed"},
	{StrID_Reveal_Param_Name,		"Reveal (%)"},
	{StrID_Fluidity_Param_Name,		"Fluidity"},
	{StrID_Detail_Param_Name,		"Detail"},
	{StrID_Edge_Softness_Param_Name, "Edge Softness"},
	{StrID_ColorA_Param_Name,		"Preview Color A"},
	{StrID_ColorB_Param_Name,		"Preview Color B"},
	{StrID_Center_Param_Name,		"Center"},
	{StrID_Mode_Param_Name,			"Output Mode"},
	{StrID_Mode_Choices,			"Mask (B&W)|Preview (Color)|Multiply|Screen|Overlay|Add|Subtract"},
	{StrID_Enabled_Param_Name,		"Enabled"},
	{StrID_Color_Param_Name,		"Color"},
	{StrID_Opacity_Param_Name,	"Opacity (%)"}
};


char	*GetStringPtr(int strNum)
{
	return g_strs[strNum].str;
}
	