// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

#include "Malterlib_Numeric_Float_Internal.hpp"

namespace NMib::NNumeric
{
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_0()
	{
		fp_SetIntegerData(0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_0_5()
	{
		static_assert(mc_ExponentBits >= 2, "fp_Set_0_5 requires at least two exponent bits");

		if constexpr (mc_ExponentBits > 2)
			f_SetAllBits(0, fs_GetExponentBits(-1), 0);
		else
			f_SetAllBits(0, 0, fg_Convert<CInteger>(1) << (mc_MantissaBits - 1)); // With two exponent bits, 0.5 is subnormal
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_1()
	{
		f_SetAllBits(0, fs_GetExponentBits(0), 0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_2()
	{
		f_SetAllBits(0, fs_GetExponentBits(1), 0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_E()
	{
		CInternalFloat Temp = CInternalFloat::fs_EulersNumber();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Pi()
	{
		CInternalFloat Temp = CInternalFloat::fs_Pi();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Euler()
	{
		CInternalFloat Temp = CInternalFloat::fs_Euler();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Sqrt2()
	{
		CInternalFloat Temp = CInternalFloat::fs_Sqrt2();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_GoldenRatio()
	{
		CInternalFloat Temp = CInternalFloat::fs_GoldenRatio();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Log2_10()
	{
		CInternalFloat Temp = CInternalFloat::fs_Log2_10();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Log10_2()
	{
		CInternalFloat Temp = CInternalFloat::fs_Log10_2();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_LogE_10()
	{
		CInternalFloat Temp = CInternalFloat::fs_LogE_10();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Log10_E()
	{
		CInternalFloat Temp = CInternalFloat::fs_Log10_E();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Log2_E()
	{
		CInternalFloat Temp = CInternalFloat::fs_Log2_E();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_LogE_2()
	{
		CInternalFloat Temp = CInternalFloat::fs_LogE_2();
		*this = Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_Inf()
	{
		f_SetAllBits(0, fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits), 0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_NegInf()
	{
		f_SetAllBits(1, fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits), 0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_QNan()
	{
		f_SetAllBits(0, fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits), (CUnsignedInteger(1) << (aint)(mc_MantissaBits - 1)) | 1);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_SNan()
	{
		f_SetAllBits(0, fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits), 1);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_NegQNan()
	{
		f_SetAllBits(1, fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits), (CUnsignedInteger(1) << (aint)(mc_MantissaBits - 1)) | 1);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_Set_NegSNan()
	{
		f_SetAllBits(1, fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits), 1);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_MaxExponent() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp = fs_FromInt(CInteger(1) << (aint)(mc_ExponentBits - 1));

					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_SmallestDenormal() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.f_SetAllBits(0, 0, 1);
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_NegSmallestDenormal() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.f_SetAllBits(1, 0, 1);
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Smallest() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.f_SetAllBits(0, 1, 0);
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_NegSmallest() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.f_SetAllBits(1, 1, 0);
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_LimitMin() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					if constexpr (mc_SignBits != 0)
					{
						Temp.f_SetAllBits
							(
								1
								, fs_GetExponentBits(fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits - 1))
								, (fg_Convert<CInteger>(1) << mc_MantissaBits) - fg_Convert<CInteger>(1)
							)
						;
					}
					else
						Temp = fs_Zero();

					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_LimitMax() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.f_SetAllBits(0, fs_GetExponentBits(fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits - 1)), (fg_Convert<CInteger>(1) << mc_MantissaBits) - fg_Convert<CInteger>(1));
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Epsilon() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					CEmulatedFloat Temp;
					Temp.f_SetAllBits(0, fs_GetExponentBits(0), fg_Convert<CInteger>(1));
					Temp -= CEmulatedFloat::fs_One();
					return Temp.f_GetAsInteger();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Zero() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_0();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Half() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_0_5();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_One() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_1();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Two() -> TCFloat
	{
		DMibFloatConstexprCache(TCFloat) s_Cache;
		return s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_2();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_EulersNumber() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_E();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Pi() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Pi();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Sqrt2() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Sqrt2();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Euler() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Euler();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_GoldenRatio() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_GoldenRatio();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Log10_2() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Log10_2();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Log2_10() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Log2_10();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Log10_E() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Log10_E();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_LogE_10() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_LogE_10();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Log2_E() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_Log2_E();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_LogE_2() -> TCFloat
	{
		static TCFloat s_Cache
			(
				[]
				{
					TCFloat Temp;
					Temp.fp_Set_LogE_2();
					return Temp.fp_GetIntegerData();
				}()
				, EConstexprInitialization_Force
			)
		;
		return s_Cache;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetSignBits() const -> CInteger
	{
		if constexpr (mc_SignBits != 0)
			return (fp_GetIntegerData() & (fg_PowerOfTwoMinusOne<CInteger>(mc_SignBits) << (aint)(mc_SignBitPos))) >> (aint)(mc_SignBitPos);
		else
			return 0;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetExponentBits() const -> CInteger
	{
		return (fp_GetIntegerData() & (fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits) << (aint)(mc_ExponentBitPos))) >> (aint)(mc_ExponentBitPos);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetMantissaBits() const -> CInteger
	{
		return (fp_GetIntegerData() & (fg_PowerOfTwoMinusOne<CInteger>(mc_MantissaBits) << (aint)(mc_MantissaBitPos))) >> (aint)(mc_MantissaBitPos);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetSign() const -> CInteger
	{
		return CInteger(1) - (f_GetSignBits() << 1);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetExponent() const -> CInteger
	{
		constexpr CInteger c_ExponentBias = (CInteger(1) << (aint)(mc_ExponentBits - 1)) - CInteger(1);
		CInteger ExponentBits = f_GetExponentBits();
		if (ExponentBits != 0)
			return ExponentBits - c_ExponentBias;
		else
			return CInteger(1) - c_ExponentBias;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetMantissa() const -> CInteger
	{
		if (f_GetExponentBits() == 0)
			return f_GetMantissaBits();
		else
			return (CInteger(1) << (aint)(mc_MantissaBits)) | f_GetMantissaBits();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetDenormalizedMantissa() const
		-> CInteger
	{
		return f_GetMantissaBits();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetNormalized
		(
			CInteger &o_Exponent
			, CInteger &o_Mantissa
		)
		const
	{
		constexpr CInteger c_ExponentBias = (CInteger(1) << (aint)(mc_ExponentBits - 1)) - CInteger(1);
		CInteger ExponentBits = f_GetExponentBits();
		if (ExponentBits != 0)
		{
			o_Exponent = ExponentBits - c_ExponentBias;
			o_Mantissa = (CInteger(1) << (aint)(mc_MantissaBits)) | f_GetMantissaBits();
		}
		else
		{
			// Denormalized
			auto Exponent = CInteger(1) - c_ExponentBias;
			auto Mantissa = f_GetMantissaBits();

			if (Mantissa)
			{
				auto MaxMantissa = CInteger(1) << mc_MantissaBits;

				while (Mantissa < MaxMantissa)
				{
					--Exponent;
					Mantissa = Mantissa << 1;
				}
			}
			else
				Exponent = -c_ExponentBias - fg_Convert<CInteger>(aint(mc_MantissaBits)); // Zero

			o_Exponent = Exponent;
			o_Mantissa = Mantissa;
		}
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetAllBits
		(
			CUnsignedInteger const &_Sign
			, CUnsignedInteger const &_Exponent
			, CUnsignedInteger const &_Mantissa
		)
	{
		CUnsignedInteger Data{0};
		if constexpr (mc_SignBits != 0)
			Data |= ((_Sign & fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_SignBits)) << (aint)(mc_SignBitPos));

		if constexpr (mc_UnusedBits != 0)
		{
			// Emulate x86 extended format
			// 0 and denormal = 0
			// Invalid and normalized = 1
			CUnsignedInteger const UnusedMask = fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_UnusedBits) << mc_UnusedBitPos;
			if (_Exponent != 0)
				Data |= UnusedMask;
		}
		Data |= ((_Exponent & fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits)) << (aint)(mc_ExponentBitPos));
		Data |= ((_Mantissa & fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_MantissaBits)) << (aint)(mc_MantissaBitPos));

		fp_SetIntegerData(Data);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetSignBits
		(
			CUnsignedInteger const &_Value
		)
	{
		if constexpr (mc_SignBits != 0)
		{
			constexpr auto c_Bits = mc_SignBits > 0 ? mc_SignBits : 1;
			constexpr auto c_BitPos = mc_SignBits > 0 ? mc_SignBitPos : 1;

			CUnsignedInteger const And = fg_PowerOfTwoMinusOne<CUnsignedInteger>(c_Bits);
			fp_SetIntegerData((fp_GetIntegerData() & ~(And << uaint(c_BitPos))) | ((_Value & And) << (aint)(c_BitPos)));
		}
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetExponentBits
		(
			CUnsignedInteger const &_Value
		)
	{
		auto Data = fp_GetIntegerData();
		if constexpr (mc_UnusedBits != 0)
		{
			// Emulate x86 extended format
			// 0 and denormal = 0
			// Invalid and normalized = 1
			CUnsignedInteger const UnusedMask = fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_UnusedBits) << mc_UnusedBitPos;
			if (_Value == 0)
				Data &= ~UnusedMask;
			else
				Data |= UnusedMask;
		}
		CUnsignedInteger const And = fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits);
		fp_SetIntegerData((Data & ~(And << uaint(mc_ExponentBitPos))) | ((_Value & And) << (aint)(mc_ExponentBitPos)));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetMantissaBits
		(
			CUnsignedInteger const &_Value
		)
	{
		CUnsignedInteger const And = fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_MantissaBits);
		fp_SetIntegerData((fp_GetIntegerData() & ~(And << uaint(mc_MantissaBitPos))) | ((_Value & And) << (aint)(mc_MantissaBitPos)));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetSign(CInteger const &_Value)
	{
		f_SetSignBits((_Value + 1) >> 1);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_GetExponentBits
		(
			CInteger const &_Value
		)
		-> CUnsignedInteger
	{
		constexpr CInteger c_ExponentBias = (CInteger(1) << (uaint(mc_ExponentBits - 1))) - CInteger(1);
		return _Value + c_ExponentBias;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetExponent(CInteger const &_Value)
	{
		constexpr CInteger c_ExponentBias = (CInteger(1) << (uaint(mc_ExponentBits - 1))) - CInteger(1);
		f_SetExponentBits(_Value + c_ExponentBias);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetMantissa(CInteger const &_Value)
	{
		f_SetMantissaBits(_Value);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetAllRound
		(
			CInteger const &_Sign
			, CInteger const &_Exponent
			, CDoubleUnsignedInteger const &_Mantissa
			, aint _AtleastExtraBits
		)
	{
		CInteger Exponent = _Exponent;
		aint ToShift = _AtleastExtraBits;
		CDoubleUnsignedInteger Mantissa = _Mantissa >> ToShift;
		constexpr CDoubleUnsignedInteger c_MinExpectedMantissa = (CDoubleUnsignedInteger(1) << ((aint)(mc_MantissaBits))) - CDoubleUnsignedInteger(1);
		constexpr CDoubleUnsignedInteger c_MaxExpectedMantissa = (CDoubleUnsignedInteger(1) << ((aint)(mc_MantissaBits + 1))) - CDoubleUnsignedInteger(1);
		while (Mantissa != 0 && Mantissa <= c_MinExpectedMantissa)
		{
			--ToShift;
			--Exponent;
			Mantissa = _Mantissa >> ToShift;
		}
		while (Mantissa > c_MaxExpectedMantissa)
		{
			++ToShift;
			++Exponent;
			Mantissa = _Mantissa >> ToShift;
		}
		constexpr CInteger c_ExponentBias = (CInteger(1) << (aint)(mc_ExponentBits - 1)) - CInteger(1);
		constexpr CInteger c_MinExponent = CInteger(1) - c_ExponentBias;

		constexpr CInteger c_MaxExponent = CInteger(1) << (aint)(mc_ExponentBits - 1);

		if (Exponent < c_MinExponent)
		{
			// Clamp before narrowing to aint. Any larger gap shifts out the entire mantissa.
			aint Diff = fg_Convert<aint>(fg_Min(CInteger(c_MinExponent - Exponent), fg_Convert<CInteger>(aint(sizeof(CDoubleInteger) * 8))));
			Exponent = c_MinExponent - 1;
			ToShift += Diff;

			if (Diff >= aint(sizeof(CDoubleInteger) * 8) || ToShift > aint(sizeof(CDoubleInteger) * 8))
			{
				ToShift = -1;
				Mantissa = 0;
				Exponent = 0;
			}
			else
				Mantissa >>= Diff;
		}
		else if (Exponent >= c_MaxExponent)
		{
			Exponent = c_MaxExponent;
			ToShift = -1;
			Mantissa = 0;
		}

		if (ToShift > 0)
		{
			// Adding the low retained bit breaks an exact tie in favor of the even mantissa.
			CDoubleUnsignedInteger const Half = CDoubleUnsignedInteger(1) << (ToShift - 1);
			CDoubleUnsignedInteger const ShiftedOut = _Mantissa & (Half | (Half - CDoubleUnsignedInteger(1)));

			if (ShiftedOut + (Mantissa & CDoubleUnsignedInteger(1)) > Half)
			{
				++Mantissa;

				// A carry out of the stored fraction advances the exponent even at the transitions from subnormal
				// to normal and from the largest finite value to infinity.
				if ((Mantissa & c_MinExpectedMantissa) == CDoubleUnsignedInteger(0))
					++Exponent;
			}
		}

		if (Exponent == 0 && Mantissa == CDoubleUnsignedInteger(0))
			f_SetAllBits(_Sign, 0, fg_Convert<CInteger>(Mantissa));
		else
			f_SetAllBits(_Sign, fs_GetExponentBits(Exponent), fg_Convert<CInteger>(Mantissa));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_IsNan() const
	{
		return f_GetExponentBits() == fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits) && f_GetMantissaBits() != 0;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_IsQNan() const
	{
		return f_GetExponentBits() == fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits)
			&& f_GetMantissaBits() != 0
			&& (f_GetMantissaBits() & (CInteger(1) << (aint)(mc_MantissaBits - 1))) != 0
		;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_IsSNan() const
	{
		static constexpr CUnsignedInteger c_Exponent = fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits) << aint(mc_ExponentBitPos);
		static constexpr CUnsignedInteger c_ExponentAndQuiet = c_Exponent | (CUnsignedInteger(1) << aint(mc_MantissaBits - 1));
		static constexpr CUnsignedInteger c_Mantissa = (CUnsignedInteger(1) << aint(mc_MantissaBits)) - CUnsignedInteger(1);

		CUnsignedInteger const Bits = fp_GetIntegerData();

		return (Bits & c_ExponentAndQuiet) == c_Exponent && (Bits & c_Mantissa) != CUnsignedInteger(0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_IsInfinity() const
	{
		return f_GetExponentBits() == fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits) && f_GetMantissaBits() == 0;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_IsInvalid() const
	{
		return f_GetExponentBits() == fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_IsDenormalized() const
	{
		return f_GetExponentBits() == 0 && f_GetMantissaBits() != 0;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_Inf() -> TCFloat
	{
		TCFloat Temp;
		Temp.f_SetAllBits(0, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), 0);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_NegInf() -> TCFloat
	{
		TCFloat Temp;
		Temp.f_SetAllBits(1, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), 0);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_QNan() -> TCFloat
	{
		TCFloat Temp;
		Temp.f_SetAllBits(0, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), (CInteger(1) << (aint)(mc_MantissaBits - 1)) | 1);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_SNan() -> TCFloat
	{
		TCFloat Temp;
		Temp.f_SetAllBits(0, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), 1);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_NegQNan() -> TCFloat
	{
		TCFloat Temp;
		Temp.f_SetAllBits(1, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), (CInteger(1) << (aint)(mc_MantissaBits - 1)) | 1);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInline auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_NegSNan() -> TCFloat
	{
		TCFloat Temp;
		Temp.f_SetAllBits(1, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), 1);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SetAsInteger(CUnsignedInteger _Value)
	{
		fp_SetIntegerData(_Value);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetAsInteger() const
		-> CUnsignedInteger
	{
		return fp_GetMaskedIntegerData();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetImplicit() -> CImplicitFloat &
		requires (mc_bIsBuiltIn)
	{
		return mp_DataStorage;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_GetImplicit() const
		-> CImplicitFloat const &
		requires (mc_bIsBuiltIn)
	{
		return mp_DataStorage;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ToInt() const -> CInteger
	{
		CExponentDifference const Exp = fg_Convert<CExponentDifference>(f_GetExponent()) - fg_Convert<CExponentDifference>(mc_MantissaBits);

		CInteger Ret;

		if (Exp >= 0)
			Ret = f_GetMantissa() << fg_Convert<aint>(Exp);
		else if (Exp <= -fg_Convert<CExponentDifference>(aint(sizeof(CInteger) * 8)))
			return 0;
		else
			Ret = f_GetMantissa() >> fg_Convert<aint>(-Exp);

		if (f_GetSignBits() != 0)
			return fg_Convert<CInteger>(fg_Convert<CUnsignedInteger>(0) - fg_Convert<CUnsignedInteger>(Ret)); // Negating the minimum signed integer would overflow
		else
			return Ret;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ToUnsignedInt() const
		-> CUnsignedInteger
	{
		CExponentDifference const Exp = fg_Convert<CExponentDifference>(f_GetExponent()) - fg_Convert<CExponentDifference>(mc_MantissaBits);

		if (Exp >= 0)
			return fg_Convert<CUnsignedInteger>(f_GetMantissa()) << fg_Convert<aint>(Exp);
		else if (Exp <= -fg_Convert<CExponentDifference>(aint(sizeof(CInteger) * 8)))
			return 0;
		else
			return fg_Convert<CUnsignedInteger>(f_GetMantissa()) >> fg_Convert<aint>(-Exp);
	}

	// Add this to the magnitude before truncating to round ties away from zero. Adding 0.5 can round the sum itself
	// to the wrong integer, both just below 0.5 and at odd integers too large to have a fractional part.
	// With two exponent bits, 0.5 is subnormal and can be added directly. A single mantissa bit would round 3 + 0.5 to infinity.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fsp_RoundAddend() -> TCFloat
	{
		TCFloat Addend;

		if constexpr (mc_ExponentBits > 2)
		{
			// Include the explicit integer bit in formats that store it.
			static constexpr CUnsignedInteger c_One(1);
			static constexpr CUnsignedInteger c_ExponentBits = (c_One << aint(mc_ExponentBits - 1)) - CUnsignedInteger(3); // Biased exponent for -2
			static constexpr CUnsignedInteger c_LowerBits = (c_One << aint(mc_MantissaBits + mc_UnusedBits)) - c_One;
			static constexpr CUnsignedInteger c_Bits = (c_ExponentBits << aint(mc_ExponentBitPos)) | c_LowerBits;

			Addend.fp_SetIntegerData(c_Bits);
		}
		else
		{
			static_assert(mc_MantissaBits >= 2, "Rounding with two exponent bits requires at least two mantissa bits");

			Addend.fp_Set_0_5();
		}

		return Addend;
	}

	// Round to the nearest integer, with ties away from zero. The result must fit in CInteger.
	// Native floating-point addition and subtraction assume a separately rounded input and round-to-nearest with ties to even.
	// MSVC uses this path for fp32 and fp64 during Windows startup. Their fs_Zero implementations must avoid
	// a cache whose destructor would have to be registered before the C runtime is ready.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ToIntRound() const -> CInteger
	{
		if (*this < fs_Zero())
			return (*this - fsp_RoundAddend()).f_ToInt();
		else
			return (*this + fsp_RoundAddend()).f_ToInt();
	}

	// As for f_ToIntRound, but the result must fit in CUnsignedInteger. Negative inputs that round to zero are valid.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ToUnsignedIntRound() const
		-> CUnsignedInteger
	{
		if (*this < fs_Zero())
			return (*this - fsp_RoundAddend()).f_ToUnsignedInt();
		else
			return (*this + fsp_RoundAddend()).f_ToUnsignedInt();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ToIntRoundTowardZero() const
		-> CInteger
	{
		return f_ToInt();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ToUnsignedIntRoundTowardZero() const
		-> CUnsignedInteger
	{
		return f_ToUnsignedInt();
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Implicit Float
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::TCFloat
		(
			CUnsignedInteger const &_Value
			, EConstexprInitialization _Initialization
		)
		: mp_DataStorage(fsp_IntegerDataToStorage(_Value))
	{
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Return by value operators
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator + (TCFloat const &_Value) const
		-> TCFloat
	{
		TCFloat Temp = *this;
		Temp += _Value;
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator - (TCFloat const &_Value) const
		-> TCFloat
	{
		TCFloat Temp = *this;
		Temp -= _Value;
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator * (TCFloat const &_Value) const
		-> TCFloat
	{
		TCFloat Temp = *this;
		Temp *= _Value;
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator / (TCFloat const &_Value) const
		-> TCFloat
	{
		TCFloat Temp = *this;
		Temp /= _Value;
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator - () const -> TCFloat
	{
		TCFloat Temp = *this;
		Temp.f_SetSignBits(!Temp.f_GetSignBits());
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator + () const -> TCFloat
	{
		return *this;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Return by reference operators
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	// Shift right and fold any discarded one bits into the low bit for rounding.
	// _nZeroBits must be a lower bound on the number of trailing zeros in _Mantissa.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fsp_ShiftRightSticky
		(
			CSumInteger const &_Mantissa
			, aint _nBits
			, aint _nZeroBits
		)
		-> CSumInteger
	{
		if (_nBits == 0)
			return _Mantissa;

		if (_nBits <= _nZeroBits) [[likely]]
			return _Mantissa >> _nBits;

		CSumInteger Shifted = _Mantissa >> _nBits;

		if ((Shifted << _nBits) != _Mantissa)
			Shifted |= CSumInteger(1);

		return Shifted;
	}

	// Pass the sign separately so subtraction works even when _Value has no sign field. Signless formats store the magnitude of the result.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_AddMagnitude
		(
			TCFloat const &_Value
			, bool _bNegative
		)
		-> TCFloat &
	{
		CInteger Sign0 = f_GetSignBits() != 0 ? CInteger(1) : CInteger(0);
		CInteger Sign1 = _bNegative ? CInteger(1) : CInteger(0);
		CInteger Exponent0;
		CInteger Exponent1;
		CInteger MantissaGet0;
		CInteger MantissaGet1;
		f_GetNormalized(Exponent0, MantissaGet0);
		_Value.f_GetNormalized(Exponent1, MantissaGet1);

		if (f_IsNan() || _Value.f_IsNan())
		{
			CInteger Sign = Sign0 ^ Sign1;
			if (f_IsNan())
				Sign = Sign0;
			else if (_Value.f_IsNan())
				Sign = Sign1;
			if (Sign)
				*this = fs_NegQNan();
			else
				*this = fs_QNan();

			return *this;
		}

		if (f_IsInfinity())
		{
			if (_Value.f_IsInfinity() && Sign0 != Sign1)
			{
				*this = fs_NegQNan();

				return *this;
			}

			if (Sign0)
				*this = fs_NegInf();
			else
				*this = fs_Inf();

			return *this;
		}
		else if (_Value.f_IsInfinity())
		{
			if (Sign1)
				*this = fs_NegInf();
			else
				*this = fs_Inf();

			return *this;
		}

		// Just below a power of two the spacing can halve. Even there, an operand smaller than a quarter of the
		// spacing above the larger magnitude cannot change the rounded result. Compare before narrowing the gap to aint.
		CInteger const IgnoredDiff = fg_Convert<CInteger>(aint(mc_MantissaBits + 3));
		bool const bFirstLarger = Exponent0 > Exponent1;
		CInteger const ExponentDiff = bFirstLarger ? CInteger(Exponent0 - Exponent1) : CInteger(Exponent1 - Exponent0);

		if (ExponentDiff >= IgnoredDiff)
		{
			if (!bFirstLarger)
			{
				*this = _Value;

				if ((_Value.f_GetSignBits() != 0) != _bNegative)
					f_SetSignBits(Sign1);
			}

			return *this;
		}

		aint const Diff = fg_Convert<aint>(ExponentDiff);

		// If alignment discards bits, subtraction can require at most one left shift to normalize the result.
		// Keep an extra bit for that shift in addition to the guard and sticky bits.
		constexpr aint c_ExtraBits = 3;
		static_assert(mc_MantissaBits + c_ExtraBits + 2 < NMib::NPrivate::gc_nBits<CSumInteger>, "CSumInteger must hold the sign, carry, leading bit, mantissa and rounding bits");

		CSumInteger Mantissa0 = CSumInteger(MantissaGet0) << c_ExtraBits;
		CSumInteger Mantissa1 = CSumInteger(MantissaGet1) << c_ExtraBits;

		CSumInteger NewMantissa;

		if (bFirstLarger)
		{
			Exponent1 = Exponent0;

			if (Sign0 != 0)
				NewMantissa = -Mantissa0;
			else
				NewMantissa = Mantissa0;

			if (Sign1 != 0)
				NewMantissa -= fsp_ShiftRightSticky(Mantissa1, Diff, c_ExtraBits);
			else
				NewMantissa += fsp_ShiftRightSticky(Mantissa1, Diff, c_ExtraBits);
		}
		else
		{
			if (Sign1 != 0)
				NewMantissa = -Mantissa1;
			else
				NewMantissa = Mantissa1;

			if (Sign0 != 0)
				NewMantissa -= fsp_ShiftRightSticky(Mantissa0, Diff, c_ExtraBits);
			else
				NewMantissa += fsp_ShiftRightSticky(Mantissa0, Diff, c_ExtraBits);
		}

		if (NewMantissa < 0)
		{
			NewMantissa = -NewMantissa;
			Sign0 = 1;
		}
		else if (Mantissa1)
			Sign0 = 0;
		else
			Sign0 = Sign0 && Sign1;

		if (NewMantissa == 0)
			Exponent1 = 0;
		else
		{
			constexpr auto c_ExpectedMantissa = (CSumInteger(1) << (aint)(mc_MantissaBits + c_ExtraBits));

			while (NewMantissa < c_ExpectedMantissa)
			{
				NewMantissa <<= 1;
				--Exponent1;
			}
		}

		f_SetAllRound(Sign0, Exponent1, fg_Convert<CDoubleUnsignedInteger>(NewMantissa), c_ExtraBits);

		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator += (TCFloat const &_Value)
		-> TCFloat &
	{
		return fp_AddMagnitude(_Value, _Value.f_GetSignBits() != 0);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator -= (TCFloat const &_Value)
		-> TCFloat &
	{
		return fp_AddMagnitude(_Value, (_Value.f_GetSignBits() != 0) == _Value.f_IsNan()); // Subtraction preserves the sign of a NaN
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator /= (TCFloat const &_Value)
		-> TCFloat &
	{
		CInteger Sign0 = f_GetSignBits();
		CInteger Sign1 = _Value.f_GetSignBits();
		CInteger Sign = Sign0 ^ Sign1;

		CInteger Exponent0;
		CInteger Exponent1;
		CInteger MantissaGet0;
		CInteger MantissaGet1;
		f_GetNormalized(Exponent0, MantissaGet0);
		_Value.f_GetNormalized(Exponent1, MantissaGet1);

		if (f_IsNan() || _Value.f_IsNan())
		{
			if (f_IsNan())
				Sign = Sign0;
			else if (_Value.f_IsNan())
				Sign = Sign1;
			if (Sign)
			{
				*this = fs_NegQNan();
				return *this;
			}
			else
			{
				*this = fs_QNan();
				return *this;
			}
		}

		if (_Value.f_IsInfinity())
		{
			if (f_IsInfinity())
			{
				*this = fs_NegQNan();
				return *this;
			}
			if (Sign)
			{
				*this = -fs_Zero();
				return *this;
			}
			else
			{
				*this = fs_Zero();
				return *this;
			}
		}
		else if (f_IsInfinity())
		{
			if (Sign)
			{
				*this = fs_NegInf();
				return *this;
			}
			else
			{
				*this = fs_Inf();
				return *this;
			}
		}
		if (MantissaGet1 == 0)
		{
			if (MantissaGet0 == 0)
			{
				*this = fs_NegQNan();
				return *this;
			}
			else
			{
				if (Sign)
				{
					*this = fs_NegInf();
					return *this;
				}
				else
				{
					*this = fs_Inf();
					return *this;
				}
			}
		}
		else if (MantissaGet0 == 0)
		{
			if (Sign)
			{
				*this = -fs_Zero();
				return *this;
			}
			else
			{
				*this = fs_Zero();
				return *this;
			}
		}

		CInteger Exponent = Exponent0 - Exponent1;
		CDoubleUnsignedInteger Mantissa0 = MantissaGet0;
		Mantissa0 <<= (aint)((mc_StorageBits * 2 - 1) - mc_MantissaBits);
		CDoubleUnsignedInteger Mantissa1 = MantissaGet1;
		CDoubleUnsignedInteger NewMantissa = (Mantissa0 / Mantissa1);

		CDoubleUnsignedInteger CheckRounding = NewMantissa * Mantissa1;

		if (CheckRounding < Mantissa0)
			NewMantissa |= CDoubleUnsignedInteger(1); // Adding 1 could carry into the rounding bit and create a false tie

		umint nBitsLeft = (mc_StorageBits * 2 - 1) - mc_MantissaBits;

		f_SetAllRound(Sign, Exponent, NewMantissa, (aint)(nBitsLeft - mc_MantissaBits));

		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator *= (TCFloat const &_Value)
		-> TCFloat &
	{
		CInteger Sign0 = f_GetSignBits();
		CInteger Sign1 = _Value.f_GetSignBits();
		CInteger Sign = Sign0 ^ Sign1;
		CInteger Exponent0;
		CInteger Exponent1;
		CInteger MantissaGet0;
		CInteger MantissaGet1;
		f_GetNormalized(Exponent0, MantissaGet0);
		_Value.f_GetNormalized(Exponent1, MantissaGet1);

		if (f_IsNan() || _Value.f_IsNan())
		{
			if (f_IsNan())
				Sign = Sign0;
			else if (_Value.f_IsNan())
				Sign = Sign1;
			if (Sign)
			{
				*this = fs_NegQNan();
				return *this;
			}
			else
			{
				*this = fs_QNan();
				return *this;
			}
		}

		if (_Value.f_IsInfinity() || f_IsInfinity())
		{
			if (MantissaGet1 == 0 || MantissaGet0 == 0)
			{
				*this = fs_NegQNan();
				return *this;
			}
			if (Sign)
			{
				*this = fs_NegInf();
				return *this;
			}
			else
			{
				*this = fs_Inf();
				return *this;
			}
		}

		CDoubleUnsignedInteger Mantissa0 = MantissaGet0;
		CDoubleUnsignedInteger Mantissa1 = MantissaGet1;
		CInteger Exponent = Exponent0 + Exponent1;
		CDoubleUnsignedInteger NewMantissa = Mantissa0 * Mantissa1;
		if (NewMantissa == 0)
			Exponent = 0;
		f_SetAllRound(Sign, Exponent, NewMantissa, mc_MantissaBits);
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator ++ () -> TCFloat &
	{
		*this = *this + fs_One();
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator -- () -> TCFloat &
	{
		*this = *this - fs_One();
		return *this;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Postfix operators
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator ++ (int) -> TCFloat
	{
		TCFloat Ret = *this;
		++(*this);
		return Ret;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator -- (int) -> TCFloat
	{
		TCFloat Ret = *this;
		--(*this);
		return Ret;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Trigomethric
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Sin() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Cos() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Tan() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SinH() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_CosH() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_TanH() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ArcSin() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ArcCos() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ArcTan() const -> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ArcTan(TCFloat const &_Source) const
		-> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Logarithm and exponent
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	// The input must be a NaN. Quiet it without changing its sign or payload.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fp_GetQuietNaN() const -> TCFloat
	{
		TCFloat NaN = *this;
		NaN.f_SetMantissaBits(NaN.f_GetMantissaBits() | (CInteger(1) << aint(mc_MantissaBits - 1)));

		return NaN;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ExpN() const -> TCFloat
	{
		if (f_IsNan())
			return fp_GetQuietNaN();
		if (f_IsInfinity())
			return f_GetSignBits() != 0 ? fs_Zero() : fs_Inf();
		if (*this > fs_MaxExponent())
			return fs_Inf();

		CInternalFloat Temp = *this;
		Temp.f_ExpN();
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_LogN() const -> TCFloat
	{
		if (f_GetSignBits())
		{
			if (*this == fs_Zero())
				return fs_NegInf();
			else
				return fs_NegQNan();
		}
		if (f_IsNan())
		{
			if (f_GetSignBits())
				return fs_NegQNan();
			else
				return fs_QNan();
		}
		if (*this == fs_One())
			return fs_Zero();
		CInternalFloat Temp = *this;
		if (Temp.m_Mantissa == 0)
			return fs_NegInf();
		if (Temp.m_Sign)
			return fs_NegQNan();
		if (f_IsInfinity())
			return fs_Inf();
		Temp.f_LogN();
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Exp10() const -> TCFloat
	{
		if (f_IsNan())
			return fp_GetQuietNaN();
		if (f_IsInfinity())
			return f_GetSignBits() != 0 ? fs_Zero() : fs_Inf();
		if (*this > fs_MaxExponent())
			return fs_Inf();

		CInternalFloat Temp = *this;
		Temp.f_Exp10();
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Log10() const -> TCFloat
	{
		if (f_GetSignBits())
		{
			if (*this == fs_Zero())
				return fs_NegInf();
			else
				return fs_NegQNan();
		}
		if (f_IsNan())
		{
			if (f_GetSignBits())
				return fs_NegQNan();
			else
				return fs_QNan();
		}
		if (*this == fs_One())
			return fs_Zero();
		CInternalFloat Temp = *this;
		if (Temp.m_Mantissa == 0)
			return fs_NegInf();
		if (Temp.m_Sign)
			return fs_NegQNan();
		if (f_IsInfinity())
			return fs_Inf();
		Temp.f_Log10();
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Exp2() const -> TCFloat
	{
		if (f_IsNan())
			return fp_GetQuietNaN();
		if (f_IsInfinity())
			return f_GetSignBits() != 0 ? fs_Zero() : fs_Inf();
		if (*this > fs_MaxExponent())
			return fs_Inf();

		CInternalFloat Temp = *this;
		Temp.f_Exp2();
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Log2() const -> TCFloat
	{
		if (f_GetSignBits())
		{
			if (*this == fs_Zero())
				return fs_NegInf();
			else
				return fs_NegQNan();
		}
		if (f_IsNan())
		{
			if (f_GetSignBits())
				return fs_NegQNan();
			else
				return fs_QNan();
		}
		if (f_IsNan())
		{
			if (f_GetSignBits())
				return fs_NegQNan();
			else
				return fs_QNan();
		}
		if (*this == fs_One())
			return fs_Zero();
		CInternalFloat Temp = *this;
		if (Temp.m_Mantissa == 0)
			return fs_NegInf();
		if (Temp.m_Sign)
			return fs_NegQNan();
		if (f_IsInfinity())
			return fs_Inf();
		Temp.f_Log2();
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Exp(TCFloat const &_Base) const
		-> TCFloat
	{
		return _Base.f_Pow(*this);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Log(TCFloat const &_Base) const
		-> TCFloat
	{
		// Comparing the masked encodings with those of 1 and infinity avoids unpacking wide operands for special cases.
		static constexpr CUnsignedInteger c_UnusedBits = mc_UnusedBits != 0 ? CUnsignedInteger(1) << aint(mc_UnusedBitPos) : CUnsignedInteger(0);
		static constexpr CUnsignedInteger c_One = (fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits - 1) << aint(mc_ExponentBitPos)) | c_UnusedBits;
		static constexpr CUnsignedInteger c_Infinity = (fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits) << aint(mc_ExponentBitPos)) | c_UnusedBits;
		static constexpr CUnsignedInteger c_Quiet = CUnsignedInteger(1) << aint(mc_MantissaBits - 1);
		static constexpr CUnsignedInteger c_NaN = c_Infinity | c_Quiet;
		static constexpr CUnsignedInteger c_Sign = mc_SignBits != 0 ? CUnsignedInteger(1) << aint(mc_SignBitPos) : CUnsignedInteger(0);
		static constexpr CUnsignedInteger c_NegativeInfinity = c_Infinity | c_Sign;

		enum class ELogarithm
		{
			mc_Zero
			, mc_Finite
			, mc_Infinite
			, mc_Undefined
			, mc_NaN
		};

		// The comparisons assume sign values of 0 or 1. Formats with an explicit integer bit must set it when the exponent field is nonzero.
		auto fClassify = [](CUnsignedInteger const &_Bits, bool &o_bNegative) -> ELogarithm
			{
				o_bNegative = true;

				if (mc_SignBits != 0 && _Bits >= c_Sign)
				{
					if (_Bits == c_Sign)
						return ELogarithm::mc_Infinite;
					else
						return _Bits > c_NegativeInfinity ? ELogarithm::mc_NaN : ELogarithm::mc_Undefined;
				}

				auto const Order = _Bits <=> c_One;

				if (Order < 0)
					return _Bits == CUnsignedInteger(0) ? ELogarithm::mc_Infinite : ELogarithm::mc_Finite;

				o_bNegative = false;

				if (Order == 0)
					return ELogarithm::mc_Zero;

				auto const InfinityOrder = _Bits <=> c_Infinity;

				if (InfinityOrder < 0)
					return ELogarithm::mc_Finite;
				else
					return InfinityOrder == 0 ? ELogarithm::mc_Infinite : ELogarithm::mc_NaN;
			}
		;

		CUnsignedInteger const Bits = fp_GetMaskedIntegerData();
		CUnsignedInteger const BaseBits = _Base.fp_GetMaskedIntegerData();
		bool bNegative;
		bool bBaseNegative;
		ELogarithm const Logarithm = fClassify(Bits, bNegative);
		ELogarithm const BaseLogarithm = fClassify(BaseBits, bBaseNegative);

		if (Logarithm == ELogarithm::mc_Finite && BaseLogarithm == ELogarithm::mc_Finite)
		{
			CInternalFloat Temp = *this;
			CInternalFloat TempLog = _Base;

			TempLog.f_Log2();

			Temp.f_Log2();

			Temp.f_Div(TempLog);

			return Temp.f_GetFloat();
		}

		TCFloat Ret;

		if (Logarithm == ELogarithm::mc_NaN)
			Ret.fp_SetIntegerData(Bits | c_Quiet);
		else if (BaseLogarithm == ELogarithm::mc_NaN)
			Ret.fp_SetIntegerData(BaseBits | c_Quiet);
		else if (Logarithm == ELogarithm::mc_Undefined || BaseLogarithm == ELogarithm::mc_Undefined || Logarithm == BaseLogarithm)
			Ret.fp_SetIntegerData(c_NaN); // Both 0/0 and infinity/infinity are indeterminate
		else if (Logarithm > BaseLogarithm)
			Ret.fp_SetIntegerData(bNegative != bBaseNegative ? c_NegativeInfinity : c_Infinity);
		else
			Ret.fp_SetIntegerData(bNegative != bBaseNegative ? c_Sign : CUnsignedInteger(0));

		return Ret;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Power
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Sqrt() const -> TCFloat
	{
		if (f_GetSignBits() != 0)
		{
			if (*this == fs_Zero())
				return -fs_Zero();
			return fs_NegQNan();
		}
		if (*this == fs_Zero())
			return fs_Zero();
		else if (*this == fs_Inf())
			return fs_Inf();
		else if (f_IsNan())
			return fs_QNan();
		CInternalFloat Temp = *this;
		CInternalFloat Prev = Temp;
		CInternalFloat Two = fs_Two();
		Temp.f_Div(Two);

		while (!Prev.f_AlmostEqual(Temp, 1) || (Prev.m_MantissaBits < (t_MantissaBits + 2) && !Prev.f_AlmostEqual(Temp, 0)))
		{
			Prev = Temp;
			Temp = *this;
			Temp.f_Div(Prev);
			Temp.f_Add(Prev);
			Temp.f_Div(Two);
		}
		return Temp.f_GetFloat();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Sqr() const -> TCFloat
	{
		return (*this) * (*this);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Pow(TCFloat const &_Power) const
		-> TCFloat
	{
		// The identities x^0 = 1 and 1^x = 1 apply to quiet NaNs. A signaling NaN takes precedence.
		if (_Power == fs_Zero())
			return f_IsSNan() ? fp_GetQuietNaN() : fs_One();
		if (*this == fs_One())
			return _Power.f_IsSNan() ? _Power.fp_GetQuietNaN() : fs_One();
		if (_Power.f_IsNan())
			return _Power.fp_GetQuietNaN();
		if (f_IsNan())
			return fp_GetQuietNaN();
		if (_Power == fs_One())
			return *this;
		if (_Power.f_IsInfinity())
		{
			TCFloat const Magnitude = f_Abs();

			if (Magnitude == fs_One())
				return fs_One();

			return (Magnitude > fs_One()) == (_Power > fs_Zero()) ? fs_Inf() : fs_Zero();
		}

		CInternalFloat Temp = *this;
		CInternalFloat Power = _Power;
		auto NewSign = 0;
		bool bValidNegativePower = true;
		if (Temp.m_Sign)
		{
			CInternalFloat PowerRemainder = Power;
			PowerRemainder.f_Remainder();
			if (PowerRemainder.m_Mantissa)
				bValidNegativePower = false;
			bool bOverflow = false;
			auto Integer = Power.f_ToInt(bOverflow);
			if (!bOverflow && (Integer & typename CInternalFloat::CSignedMantissa(1)))
				NewSign = 1;
		}
		if (Temp.m_Mantissa == 0)
		{
			if (Power.m_Sign)
			{
				if (bValidNegativePower && NewSign)
					return -fs_Inf();
				return fs_Inf();
			}
			if (bValidNegativePower && NewSign)
				return -fs_Zero();
			return fs_Zero();
		}
		if (f_IsInfinity())
		{
			if (Power.m_Sign)
			{
				if (bValidNegativePower && NewSign)
					return -fs_Zero();
				return fs_Zero();
			}
			if (Temp.m_Sign)
			{
				if (bValidNegativePower && NewSign)
					return -fs_Inf();
			}
			return fs_Inf();
		}
		if (!bValidNegativePower)
			return fs_NegQNan();
		if (*this == -fs_One())
		{
			if (!!Power.m_Sign && NewSign)
				return -fs_One();
			if (!!Temp.m_Sign && NewSign)
				return -fs_One();
			return fs_One();
		}
		Temp.m_Sign = 0;
		Temp.f_Log2();
		Temp.f_Mul(Power);
		Temp.f_Exp2();
		Temp.m_Sign = NewSign;
		return Temp.f_GetFloat();
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Integer functions
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Floor() const -> TCFloat
	{
		TCFloat Temp = *this;
		if (Temp.f_IsNan())
		{
			if (Temp.f_GetSignBits())
				return fs_NegQNan();
			else
				return fs_QNan();
		}
		CInteger Exponent = f_GetExponent();
		if (Exponent > CInteger(mc_MantissaBits + 1))
		{
			// No decimals exists
			return Temp;
		}

		if (Temp < fs_Zero())
		{
			if (f_GetExponent() < 0)
				return -fs_One();

			CInteger TempInt = Temp.f_ToInt();
			auto Return = fs_FromInt(TempInt);
			if (Return > Temp)
				return fs_FromInt(TempInt - 1);
			return Return;
		}
		else
		{
			if (Temp == fs_Zero())
			{
				if (Temp.f_GetSignBits())
					return -fs_Zero();
				return fs_Zero();
			}
			if (f_GetExponent() < 0)
			{
				// Less than 0
				return fs_Zero();
			}
			CInteger TempInt = Temp.f_ToInt();
			return fs_FromInt(TempInt);
		}
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Fraction() const -> TCFloat
	{
		return *this - f_Floor();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Ceil() const -> TCFloat
	{
		TCFloat Temp = *this;
		if (Temp.f_IsNan())
		{
			if (Temp.f_GetSignBits())
				return fs_NegQNan();
			else
				return fs_QNan();
		}
		CInteger Exponent = f_GetExponent();
		if (Exponent > CInteger(mc_MantissaBits + 1))
		{
			// No decimals exists
			return Temp;
		}

		if (Temp < fs_Zero())
		{
			if (Temp == fs_Zero())
				return -fs_Zero();
			if (f_GetExponent() < 0)
				return -fs_Zero();

			CInteger TempInt = Temp.f_ToInt();

			if constexpr (mc_ExponentBits == 2)
			{
				if (TempInt == 0)
					return -fs_Zero(); // Subnormals have exponent zero in this format, so the exponent check misses them
			}

			return fs_FromInt(TempInt);
		}
		else
		{
			if (Temp == fs_Zero())
			{
				if (Temp.f_GetSignBits())
					return -fs_Zero();
				else
					return fs_Zero();
			}
			if (f_GetExponent() < 0)
				return fs_One();
			CInteger TempInt = Temp.f_ToInt();
			auto Return = fs_FromInt(TempInt);
			if (Return < Temp)
				return fs_FromInt(TempInt + 1);
			return Return;
		}
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Abs() const -> TCFloat
	{
		TCFloat Temp = *this;
		Temp.f_SetSignBits(0); // Remove sign
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Mod(TCFloat const &_Modulu) const
		-> TCFloat
	{
		DMibPDebugBreak; // Not implemented
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_AlmostEqual
		(
			TCFloat const &_Other
			, umint _nMantissaBits
		)
		const noexcept
	{
		static constexpr CUnsignedInteger c_ExponentMask = fg_PowerOfTwoMinusOne<CUnsignedInteger>(mc_ExponentBits) << aint(mc_ExponentBitPos);
		static constexpr CUnsignedInteger c_MantissaEnd = CUnsignedInteger(1) << aint(mc_MantissaBits);
		static constexpr CUnsignedInteger c_MantissaMask = c_MantissaEnd - CUnsignedInteger(1);

		CUnsignedInteger const Bits0 = fp_GetMaskedIntegerData();
		CUnsignedInteger const Bits1 = _Other.fp_GetMaskedIntegerData();
		CUnsignedInteger const ExponentBits0 = Bits0 & c_ExponentMask;
		CUnsignedInteger const ExponentBits1 = Bits1 & c_ExponentMask;

		if (ExponentBits0 == c_ExponentMask || ExponentBits1 == c_ExponentMask)
			return Bits0 == Bits1 && (Bits0 & c_MantissaMask) == CUnsignedInteger(0); // Only identical infinities compare equal
		if (Bits0 == Bits1)
			return true;

		// For normal values, compare encodings directly to avoid unpacking and aligning wide mantissas.
		if (_nMantissaBits <= umint(mc_MantissaBits) && ExponentBits0 != CUnsignedInteger(0) && ExponentBits1 != CUnsignedInteger(0))
		{
			CUnsignedInteger const &LargerBits = Bits0 > Bits1 ? Bits0 : Bits1;
			CUnsignedInteger Diff = LargerBits - (Bits0 > Bits1 ? Bits1 : Bits0);

			if constexpr (mc_UnusedBits != 0)
			{
				if (ExponentBits0 != ExponentBits1)
					Diff -= c_MantissaEnd;
			}

			// Opposite signs and gaps of two or more exponents already exceed the tolerance.
			if (Diff >= c_MantissaEnd)
				return false;

			// Across an exponent boundary each step on the larger side counts twice in units of the smaller side.
			if (ExponentBits0 != ExponentBits1)
				Diff += LargerBits & c_MantissaMask;

			if (_nMantissaBits < 64)
				return Diff < fg_Convert<CUnsignedInteger>(uint64(1) << _nMantissaBits);
			else
				return Diff < (CUnsignedInteger(1) << aint(_nMantissaBits));
		}

		CInteger Exponent0;
		CInteger Exponent1;
		CInteger Mantissa0;
		CInteger Mantissa1;
		f_GetNormalized(Exponent0, Mantissa0);
		_Other.f_GetNormalized(Exponent1, Mantissa1);

		if (f_GetSignBits() != _Other.f_GetSignBits())
			return Mantissa0 == 0 && Mantissa1 == 0;

		bool const bFirstLarger = Exponent0 > Exponent1;
		CInteger const &LargerExponent = bFirstLarger ? Exponent0 : Exponent1;
		CInteger const &SmallerExponent = bFirstLarger ? Exponent1 : Exponent0;

		// Compare in units of the smaller exponent. Reject gaps beyond the tolerance or the space available
		// to align the larger mantissa, even when the caller allows a wider difference.
		constexpr umint c_nMaxShift = sizeof(CDoubleUnsignedInteger) * 8 - (mc_MantissaBits + 1);
		CInteger const Diff = LargerExponent - SmallerExponent;

		if (Diff > fg_Convert<CInteger>(aint(fg_Min(_nMantissaBits, c_nMaxShift))))
			return false;

		aint const nShift = fg_Convert<aint>(Diff);
		auto fIsWithinAllowed = [&]<typename tf_CAligned>(tf_CAligned _Larger, tf_CAligned const &_Smaller) -> bool
			{
				_Larger <<= nShift;
				tf_CAligned const AlignedDiff = _Larger > _Smaller ? _Larger - _Smaller : _Smaller - _Larger;

				return _nMantissaBits >= sizeof(tf_CAligned) * 8 || AlignedDiff < (tf_CAligned(1) << aint(_nMantissaBits));
			}
		;

		CInteger const &LargerMantissa = bFirstLarger ? Mantissa0 : Mantissa1;
		CInteger const &SmallerMantissa = bFirstLarger ? Mantissa1 : Mantissa0;

		if (nShift <= aint(sizeof(CUnsignedInteger) * 8) - (mc_MantissaBits + 1))
			return fIsWithinAllowed(fg_Convert<CUnsignedInteger>(LargerMantissa), fg_Convert<CUnsignedInteger>(SmallerMantissa));
		else
			return fIsWithinAllowed(fg_Convert<CDoubleUnsignedInteger>(LargerMantissa), fg_Convert<CDoubleUnsignedInteger>(SmallerMantissa));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator == (TCFloat const &_Value) const noexcept
	{
		if (f_IsNan() || _Value.f_IsNan())
			return false;

		if (fp_GetMaskedIntegerData() == _Value.fp_GetMaskedIntegerData())
			return true;

		CInteger Sign0 = f_GetSignBits();
		CInteger Sign1 = _Value.f_GetSignBits();

		if (Sign0 != Sign1)
		{
			CInteger Exponent0;
			CInteger Exponent1;
			CInteger Mantissa0;
			CInteger Mantissa1;
			f_GetNormalized(Exponent0, Mantissa0);
			_Value.f_GetNormalized(Exponent1, Mantissa1);

			if (Mantissa0 == 0 && Mantissa1 == 0 && Exponent0 == Exponent1)
				return true;
		}

		return false;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_EqualIncludingNan
		(
			TCFloat const &_Value
		)
		const
	{
		if (f_IsNan() || _Value.f_IsNan())
		{
			if (f_IsQNan() && _Value.f_IsQNan())
				return f_GetSignBits() == _Value.f_GetSignBits();
			if (f_IsSNan() && _Value.f_IsSNan())
				return f_GetSignBits() == _Value.f_GetSignBits();
			return false;
		}

		return *this == _Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator <=> (TCFloat const &_Value) const noexcept
		-> COrdering_Partial
	{
		if (f_IsNan() || _Value.f_IsNan())
			return COrdering_Partial::unordered;

		CInteger Sign0 = f_GetSignBits();
		CInteger Sign1 = _Value.f_GetSignBits();
		CInteger Exponent0;
		CInteger Exponent1;
		CInteger Mantissa0;
		CInteger Mantissa1;
		f_GetNormalized(Exponent0, Mantissa0);
		_Value.f_GetNormalized(Exponent1, Mantissa1);

		if (Sign1 < Sign0)
		{
			if (Mantissa0 == 0 && Mantissa1 == 0 && Exponent0 == Exponent1)
				return COrdering_Partial::equivalent;
			return COrdering_Partial::less;
		}
		else if (Sign1 > Sign0)
		{
			if (Mantissa0 == 0 && Mantissa1 == 0 && Exponent0 == Exponent1)
				return COrdering_Partial::equivalent;
			return COrdering_Partial::greater;
		}

		if (Sign0)
		{
			if (Exponent0 > Exponent1)
				return COrdering_Partial::less;
			else if (Exponent0 < Exponent1)
				return COrdering_Partial::greater;
			if (Mantissa0 > Mantissa1)
				return COrdering_Partial::less;
			else if (Mantissa0 < Mantissa1)
				return COrdering_Partial::greater;
		}
		else
		{
			if (Exponent0 < Exponent1)
				return COrdering_Partial::less;
			else if (Exponent0 > Exponent1)
				return COrdering_Partial::greater;
			if (Mantissa0 < Mantissa1)
				return COrdering_Partial::less;
			else if (Mantissa0 > Mantissa1)
				return COrdering_Partial::greater;
		}

		return COrdering_Partial::equivalent;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_SpaceshipIncludingNan
		(
			TCFloat const &_Value
		)
		const
		-> COrdering_Partial
	{
		if (f_IsNan() || _Value.f_IsNan())
		{
			if (auto Compare = f_IsQNan() <=> _Value.f_IsQNan(); Compare != 0)
				return Compare;

			if (auto Compare = f_IsSNan() <=> _Value.f_IsSNan(); Compare != 0)
				return Compare;

			return COrdering_Partial::equivalent;
		}

		return *this <=> _Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator bool () const
	{
		return !(*this == fs_Zero());
	}
}
