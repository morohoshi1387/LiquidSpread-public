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

#if defined(MSWindows)
#pragma warning(disable : 4819)
#endif

#include <cmath>
#include "third_party/PerlinNoise/PerlinNoise.hpp"
#include "LiquidSpread.h"
#include <stdio.h>

static PF_Err 
About (	
	PF_InData		*in_data,
	PF_OutData		*out_data,
	PF_ParamDef		*params[],
	PF_LayerDef		*output )
{
	AEGP_SuiteHandler suites(in_data->pica_basicP);
	
	suites.ANSICallbacksSuite1()->sprintf(
        out_data->return_msg,
        "%s v%d.%d\r%s",
        STR(StrID_Name),
        MAJOR_VERSION,
        MINOR_VERSION,
        STR(StrID_Description));
        
	return PF_Err_NONE;
}

static PF_Err 
GlobalSetup (	
	PF_InData		*in_data,
	PF_OutData		*out_data,
	PF_ParamDef		*params[],
	PF_LayerDef		*output )
{
	out_data->my_version = PF_VERSION(	MAJOR_VERSION, 
										MINOR_VERSION,
										BUG_VERSION, 
										STAGE_VERSION, 
										BUILD_VERSION);

	out_data->out_flags =  PF_OutFlag_DEEP_COLOR_AWARE |
							PF_OutFlag_I_WRITE_INPUT_BUFFER;	// 入力バッファへの書き込みを許可（平面への描画用）
	
	out_data->out_flags2 = PF_OutFlag2_NONE;
	
	return PF_Err_NONE;
}

static PF_Err 
ParamsSetup (	
	PF_InData		*in_data,
	PF_OutData		*out_data,
	PF_ParamDef		*params[],
	PF_LayerDef		*output )
{
	PF_Err		err		= PF_Err_NONE;
	PF_ParamDef	def;	

	AEFX_CLR_STRUCT(def);
	PF_ADD_FLOAT_SLIDERX(	"Global Reveal (%)", 
							0, 100.0, 0, 100.0, 50.0,
							PF_Precision_HUNDREDTHS, 0, 0, REVEAL_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_FLOAT_SLIDERX(	"Global Seed", 
							0, 1000, 0, 1000, 0,
							PF_Precision_INTEGER, 0, 0, SEED_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_FLOAT_SLIDERX(	"Fluidity", 
							0, 10.0, 0, 10.0, 3.0,
							PF_Precision_HUNDREDTHS, 0, 0, FLUIDITY_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_FLOAT_SLIDERX(	"Detail", 
							1, 8, 1, 5, 3,
							PF_Precision_INTEGER, 0, 0, DETAIL_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_FLOAT_SLIDERX(	"Edge Softness", 
							0.001, 1.0, 0.001, 0.5, 0.1,
							PF_Precision_THOUSANDTHS, 0, 0, EDGE_SOFTNESS_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_FLOAT_SLIDERX(	"Global Opacity (%)", 
							0, 100.0, 0, 100.0, 100.0,
							PF_Precision_HUNDREDTHS, 0, 0, OPACITY_GLOBAL_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_COLOR(	"Preview Color A", 
					255, 255, 255, COLOR_A_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_COLOR(	"Preview Color B", 
					0, 0, 0, COLOR_B_DISK_ID);

	AEFX_CLR_STRUCT(def);
	PF_ADD_POPUP(	"Output Mode",
					7,
					1,
					"Mask (B&W)|Preview (Color)|Multiply|Screen|Overlay|Add|Subtract",
					MODE_DISK_ID);

	// Multi-Center Groups
	for (int i = 0; i < MAX_CENTERS; i++) {
		char name[64];
		sprintf_s(name, "Center %d", i + 1);
		
		AEFX_CLR_STRUCT(def);
		PF_ADD_TOPIC(name, CENTER_GROUP_OFFSET + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		PF_ADD_CHECKBOX(STR(StrID_Enabled_Param_Name), "", (i == 0) ? 1 : 0, 0, ENABLED_1_DISK_ID + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		PF_ADD_POINT("Position", 50, 50, false, CENTER_1_DISK_ID + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		PF_ADD_FLOAT_SLIDERX("Reveal (%)", 0, 100.0, 0, 100.0, 0.0, PF_Precision_HUNDREDTHS, 0, 0, REVEAL_1_DISK_ID + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		PF_ADD_FLOAT_SLIDERX("Seed Offset", 0, 1000, 0, 1000, 0, PF_Precision_INTEGER, 0, 0, SEED_1_DISK_ID + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		PF_ADD_FLOAT_SLIDERX(STR(StrID_Opacity_Param_Name), 0, 100.0, 0, 100.0, 100.0, PF_Precision_HUNDREDTHS, 0, 0, OPACITY_1_DISK_ID + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		// デフォルト色をセンターごとに変える (白, 赤, 青, 緑, 黄)
		A_u_char dr = 255, dg = 255, db = 255;
		if (i == 1) { dg = 0; db = 0; } // Red
		else if (i == 2) { dr = 0; dg = 0; } // Blue
		else if (i == 3) { dr = 0; db = 0; } // Green
		else if (i == 4) { db = 0; } // Yellow

		PF_ADD_COLOR(STR(StrID_Color_Param_Name), dr, dg, db, COLOR_1_DISK_ID + i * CENTER_GROUP_SPACE);

		AEFX_CLR_STRUCT(def);
		PF_END_TOPIC(CENTER_GROUP_OFFSET + i * CENTER_GROUP_SPACE + CENTER_GROUP_SPACE - 1);
	}
	
	out_data->num_params = LIQUIDSPREAD_NUM_PARAMS;

	return err;
}

struct PixelMix {
	float pattern = 0.0f;
	float weight_sum = 0.0f;
	float mixed_r = 0.0f;
	float mixed_g = 0.0f;
	float mixed_b = 0.0f;
};

static PixelMix
SamplePixel(const LiquidSpreadInfo& info, A_long x, A_long y)
{
	// 既存の模様を保つため、既定の置換テーブルを使い、Seed は Z 座標に反映する。
	static constexpr siv::BasicPerlinNoise<float> noise;
	const float nx = static_cast<float>(x) * 0.005f;
	const float ny = static_cast<float>(y) * 0.005f;
	const float fluidity = static_cast<float>(info.fluidity);
	const float softness = static_cast<float>(info.edge_softness) * 0.5f;
	PixelMix mix;

	for (int i = 0; i < info.num_active_centers; ++i) {
		const CenterInfo& center = info.centers[i];
		if (!center.enabled) continue;

		const float nz = static_cast<float>(center.seed) * 12.34f;
		const float dx = noise.noise3D(nx, ny, nz) * fluidity * 0.5f;
		const float dy = noise.noise3D(nx + 10.0f, ny + 10.0f, nz) * fluidity * 0.5f;
		const float distorted_x = static_cast<float>(x) + dx * 100.0f;
		const float distorted_y = static_cast<float>(y) + dy * 100.0f;

		const float cx = static_cast<float>(center.center.h);
		const float cy = static_cast<float>(center.center.v);
		const float dist = sqrtf(powf(distorted_x - cx, 2) + powf(distorted_y - cy, 2));

		// 中心から最も遠い隅までの距離で正規化する。
		const float far_x = fmaxf(fabsf(cx), fabsf(static_cast<float>(info.width) - cx));
		const float far_y = fmaxf(fabsf(cy), fabsf(static_cast<float>(info.height) - cy));
		const float max_dist = fmaxf(1.0f, sqrtf(powf(far_x, 2) + powf(far_y, 2)));
		const float t = static_cast<float>(center.reveal) * 0.015f - dist / max_dist;

		float coverage = 0.0f;
		if (t > softness) {
			coverage = 1.0f;
		} else if (t > -softness) {
			const float v = (t + softness) / (softness * 2.0f);
			coverage = v * v * (3.0f - 2.0f * v);
		}

		if (coverage > 0.001f) {
			const float weight = coverage * static_cast<float>(center.opacity * 0.01f);
			mix.mixed_r += center.color.red * weight;
			mix.mixed_g += center.color.green * weight;
			mix.mixed_b += center.color.blue * weight;
			mix.weight_sum += weight;
			mix.pattern = fmaxf(mix.pattern, weight);
		}
	}
	mix.pattern *= static_cast<float>(info.global_opacity * 0.01f);
	return mix;
}

static PF_Err
LiquidSpreadFunc8 (
	void		*refcon, 
	A_long		xL, 
	A_long		yL, 
	PF_Pixel8	*inP, 
	PF_Pixel8	*outP)
{
	PF_Err			err = PF_Err_NONE;
	LiquidSpreadInfo	*infoP = reinterpret_cast<LiquidSpreadInfo*>(refcon);
					
	if (infoP) {
		const auto [pattern, weight_sum, mixed_r, mixed_g, mixed_b] = SamplePixel(*infoP, xL, yL);

		// 出力
		if (infoP->mode == 1) { // Mask Only
			A_u_char val = (A_u_char)(pattern * 255.0f);
			outP->red = outP->green = outP->blue = val;
			outP->alpha = 255;
		} else {
			// 各センターの色を混合
			A_u_char target_r, target_g, target_b;
			if (weight_sum > 0.001f) {
				A_u_char paint_r = (A_u_char)(mixed_r / weight_sum);
				A_u_char paint_g = (A_u_char)(mixed_g / weight_sum);
				A_u_char paint_b = (A_u_char)(mixed_b / weight_sum);

				target_r = (A_u_char)(paint_r * pattern + infoP->colorB.red   * (1.0f - pattern));
				target_g = (A_u_char)(paint_g * pattern + infoP->colorB.green * (1.0f - pattern));
				target_b = (A_u_char)(paint_b * pattern + infoP->colorB.blue  * (1.0f - pattern));
			} else {
				target_r = (A_u_char)(infoP->colorA.red   * pattern + infoP->colorB.red   * (1.0f - pattern));
				target_g = (A_u_char)(infoP->colorA.green * pattern + infoP->colorB.green * (1.0f - pattern));
				target_b = (A_u_char)(infoP->colorA.blue  * pattern + infoP->colorB.blue  * (1.0f - pattern));
			}
			
			outP->alpha = (A_u_char)(inP->alpha * pattern);

			switch (infoP->mode) {
				case 2: // Preview (Color)
					outP->red = target_r; outP->green = target_g; outP->blue = target_b; break;
				case 3: // Multiply
					outP->red = (A_u_char)((inP->red * target_r) / 255);
					outP->green = (A_u_char)((inP->green * target_g) / 255);
					outP->blue = (A_u_char)((inP->blue * target_b) / 255);
					break;
				case 4: // Screen
					outP->red = (A_u_char)(255 - ((255 - inP->red) * (255 - target_r)) / 255);
					outP->green = (A_u_char)(255 - ((255 - inP->green) * (255 - target_g)) / 255);
					outP->blue = (A_u_char)(255 - ((255 - inP->blue) * (255 - target_b)) / 255);
					break;
				case 5: // Overlay
					{
						auto overlay = [](A_u_char a, A_u_char b) -> A_u_char {
							return (a < 128) ? (2 * a * b / 255) : (255 - 2 * (255 - a) * (255 - b) / 255);
						};
						outP->red = overlay(inP->red, target_r);
						outP->green = overlay(inP->green, target_g);
						outP->blue = overlay(inP->blue, target_b);
					}
					break;
				case 6: // Add
					outP->red = (A_u_char)min(255, inP->red + target_r);
					outP->green = (A_u_char)min(255, inP->green + target_g);
					outP->blue = (A_u_char)min(255, inP->blue + target_b);
					break;
				case 7: // Subtract
					outP->red = (A_u_char)max(0, inP->red - target_r);
					outP->green = (A_u_char)max(0, inP->green - target_g);
					outP->blue = (A_u_char)max(0, inP->blue - target_b);
					break;
			}
		}
	}
	return err;
}

static PF_Err
LiquidSpreadFunc16 (
	void		*refcon, 
	A_long		xL, 
	A_long		yL, 
	PF_Pixel16	*inP, 
	PF_Pixel16	*outP)
{
	PF_Err			err = PF_Err_NONE;
	LiquidSpreadInfo	*infoP = reinterpret_cast<LiquidSpreadInfo*>(refcon);
					
	if (infoP) {
		const auto [pattern, weight_sum, mixed_r, mixed_g, mixed_b] = SamplePixel(*infoP, xL, yL);

		if (infoP->mode == 1) { // Mask (B&W)
			A_u_short val = (A_u_short)(pattern * 32768.0f);
			outP->red = outP->green = outP->blue = val;
			outP->alpha = 32768;
		} else {
			A_u_short target_r, target_g, target_b;
			A_u_short colorB_r = (A_u_short)(infoP->colorB.red * 128);
			A_u_short colorB_g = (A_u_short)(infoP->colorB.green * 128);
			A_u_short colorB_b = (A_u_short)(infoP->colorB.blue * 128);

			if (weight_sum > 0.001f) {
				A_u_short paint_r = (A_u_short)((mixed_r / weight_sum) * 128);
				A_u_short paint_g = (A_u_short)((mixed_g / weight_sum) * 128);
				A_u_short paint_b = (A_u_short)((mixed_b / weight_sum) * 128);

				target_r = (A_u_short)(paint_r * pattern + colorB_r * (1.0f - pattern));
				target_g = (A_u_short)(paint_g * pattern + colorB_g * (1.0f - pattern));
				target_b = (A_u_short)(paint_b * pattern + colorB_b * (1.0f - pattern));
			} else {
				A_u_short colorA_r = (A_u_short)(infoP->colorA.red * 128);
				A_u_short colorA_g = (A_u_short)(infoP->colorA.green * 128);
				A_u_short colorA_b = (A_u_short)(infoP->colorA.blue * 128);
				
				target_r = (A_u_short)(colorA_r * pattern + colorB_r * (1.0f - pattern));
				target_g = (A_u_short)(colorA_g * pattern + colorB_g * (1.0f - pattern));
				target_b = (A_u_short)(colorA_b * pattern + colorB_b * (1.0f - pattern));
			}
			
			outP->alpha = (A_u_short)(inP->alpha * pattern);

			switch (infoP->mode) {
				case 2: // Preview
					outP->red = target_r; outP->green = target_g; outP->blue = target_b; break;
				case 3: // Multiply
					outP->red = (A_u_short)((inP->red * target_r) / 32768);
					outP->green = (A_u_short)((inP->green * target_g) / 32768);
					outP->blue = (A_u_short)((inP->blue * target_b) / 32768);
					break;
				case 4: // Screen
					outP->red = (A_u_short)(32768 - ((32768 - inP->red) * (32768 - target_r)) / 32768);
					outP->green = (A_u_short)(32768 - ((32768 - inP->green) * (32768 - target_g)) / 32768);
					outP->blue = (A_u_short)(32768 - ((32768 - inP->blue) * (32768 - target_b)) / 32768);
					break;
				case 5: // Overlay
					{
						auto overlay = [](A_u_short a, A_u_short b) -> A_u_short {
							return (a < 16384) ? (A_u_short)(2 * a * b / 32768) : (A_u_short)(32768 - 2 * (32768 - a) * (32768 - b) / 32768);
						};
						outP->red = overlay(inP->red, target_r);
						outP->green = overlay(inP->green, target_g);
						outP->blue = overlay(inP->blue, target_b);
					}
					break;
				case 6: // Add
					outP->red = (A_u_short)min(32768, inP->red + target_r);
					outP->green = (A_u_short)min(32768, inP->green + target_g);
					outP->blue = (A_u_short)min(32768, inP->blue + target_b);
					break;
				case 7: // Subtract
					outP->red = (A_u_short)max(0, inP->red - target_r);
					outP->green = (A_u_short)max(0, inP->green - target_g);
					outP->blue = (A_u_short)max(0, inP->blue - target_b);
					break;
			}
		}
	}
	return err;
}

static PF_Err 
Render (
	PF_InData		*in_data,
	PF_OutData		*out_data,
	PF_ParamDef		*params[],
	PF_LayerDef		*output )
{
	PF_Err				err		= PF_Err_NONE;
	AEGP_SuiteHandler	suites(in_data->pica_basicP);

	LiquidSpreadInfo		info;
	AEFX_CLR_STRUCT(info);
	A_long				linesL	= 0;

	linesL 			= output->extent_hint.bottom - output->extent_hint.top;
	
	PF_FpLong global_seed   = params[LIQUIDSPREAD_SEED_GLOBAL]->u.fs_d.value;
	PF_FpLong global_reveal = params[LIQUIDSPREAD_REVEAL_GLOBAL]->u.fs_d.value;

	info.fluidity      = params[LIQUIDSPREAD_FLUIDITY]->u.fs_d.value;
	info.detail        = params[LIQUIDSPREAD_DETAIL]->u.fs_d.value;
	info.edge_softness = params[LIQUIDSPREAD_EDGE_SOFTNESS]->u.fs_d.value;
	info.colorA        = params[LIQUIDSPREAD_COLOR_A]->u.cd.value;
	info.colorB        = params[LIQUIDSPREAD_COLOR_B]->u.cd.value;
	info.global_opacity = params[LIQUIDSPREAD_OPACITY_GLOBAL]->u.fs_d.value;
	info.mode          = params[LIQUIDSPREAD_MODE]->u.pd.value;

	info.width  = output->width;
	info.height = output->height;

	info.num_active_centers = 0;
	for (int i = 0; i < MAX_CENTERS; i++) {
		A_long center_idx = LIQUIDSPREAD_CENTER_GROUP_START_1 + (i * 8);
		
		info.centers[i].enabled  = (PF_Boolean)params[center_idx + 1]->u.bd.value;
		info.centers[i].center.h = (A_long)(params[center_idx + 2]->u.td.x_value >> 16);
		info.centers[i].center.v = (A_long)(params[center_idx + 2]->u.td.y_value >> 16);
		info.centers[i].reveal   = params[center_idx + 3]->u.fs_d.value + global_reveal;
		info.centers[i].seed     = params[center_idx + 4]->u.fs_d.value + global_seed;
		info.centers[i].opacity  = params[center_idx + 5]->u.fs_d.value;
		info.centers[i].color    = params[center_idx + 6]->u.cd.value;

		// 少なくとも一つ、または Enabled が真の場合に有効なデータの個数をカウント
		if (info.centers[i].enabled || i == 0) {
			info.num_active_centers = i + 1;
		}
	}
	
	if (PF_WORLD_IS_DEEP(output)){
		ERR(suites.Iterate16Suite2()->iterate(	in_data, 0, linesL,
												&params[LIQUIDSPREAD_INPUT]->u.ld, NULL,
												(void*)&info, LiquidSpreadFunc16, output));
	} else {
		ERR(suites.Iterate8Suite2()->iterate(	in_data, 0, linesL,
												&params[LIQUIDSPREAD_INPUT]->u.ld, NULL,
												(void*)&info, LiquidSpreadFunc8, output));	
	}

	return err;
}


extern "C" DllExport
PF_Err PluginDataEntryFunction2(
	PF_PluginDataPtr inPtr,
	PF_PluginDataCB2 inPluginDataCallBackPtr,
	SPBasicSuite* inSPBasicSuitePtr,
	const char* inHostName,
	const char* inHostVersion)
{
	PF_Err result = PF_Err_INVALID_CALLBACK;

	result = PF_REGISTER_EFFECT_EXT2(
		inPtr,
		inPluginDataCallBackPtr,
		"RYM Liquid Spread", // Name
		"ADBE RYM_LiquidSpread", // Match Name
		"RYM Plug-ins", // Category
		AE_RESERVED_INFO, // Reserved Info
		"EffectMain",	// Entry point
		"https://github.com/google-deepmind");	// support URL

	return result;
}


PF_Err
EffectMain(
	PF_Cmd			cmd,
	PF_InData		*in_data,
	PF_OutData		*out_data,
	PF_ParamDef		*params[],
	PF_LayerDef		*output,
	void			*extra)
{
	PF_Err		err = PF_Err_NONE;
	
	try {
		switch (cmd) {
			case PF_Cmd_ABOUT:

				err = About(in_data,
							out_data,
							params,
							output);
				break;
				
			case PF_Cmd_GLOBAL_SETUP:

				err = GlobalSetup(	in_data,
									out_data,
									params,
									output);
				break;
				
			case PF_Cmd_PARAMS_SETUP:

				err = ParamsSetup(	in_data,
									out_data,
									params,
									output);
				break;
				
			case PF_Cmd_RENDER:

				err = Render(	in_data,
								out_data,
								params,
								output);
				break;
		}
	}
	catch(PF_Err &thrown_err){
		err = thrown_err;
	}
	return err;
}
