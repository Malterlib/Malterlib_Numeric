// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NNumeric
{
	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::fs_Zero()
	{
		return 0.0;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::fs_Half()
	{
		return 0.5;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::fs_One()
	{
		return 1.0;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::fs_Two()
	{
		return 2.0;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::fsp_RoundAddend()
	{
		return 0x1.fffffffffffffp-2;
	}

	template <> DMibFloatConstexpr inline_small void CIEEEFloat64::fp_Set_0()
	{
		mp_DataStorage = 0.0;
	}

	template <> DMibFloatConstexpr inline_small void CIEEEFloat64::fp_Set_0_5()
	{
		mp_DataStorage = 0.5;
	}

	template <> DMibFloatConstexpr inline_small void CIEEEFloat64::fp_Set_1()
	{
		mp_DataStorage = 1.0;
	}

	template <> DMibFloatConstexpr inline_small void CIEEEFloat64::fp_Set_2()
	{
		mp_DataStorage = 2.0;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_E()
	{
		mp_DataStorage = 2.71828182845904523536028747135266249775724709369995;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_Pi()
	{
		mp_DataStorage = 3.14159265358979323846264338327950288419716939937510;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_Euler()
	{
		mp_DataStorage = 0.57721566490153286060651209008240243104215933593992;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_GoldenRatio()
	{
		mp_DataStorage = 1.61803398874989484820458683436563811772030917980576;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_Sqrt2()
	{
		mp_DataStorage = 1.4142135623730950488016887242097;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_Log2_10()
	{
		mp_DataStorage = 3.3219280948873623478703194294894;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_Log10_2()
	{
		mp_DataStorage = 0.30102999566398119521373889472449;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_Log2_E()
	{
		mp_DataStorage = 1.4426950408889634073599246810019;
	}

	template <> inline_small void CIEEEFloat64::fp_Set_LogE_2()
	{
		mp_DataStorage = 0.69314718055994530941723212145818;
	}

#ifdef DMibPCanDo_fp32
	template <>
	template <>
	inline_always void CIEEEFloat64::f_Assign(CIEEEFloat32 const &_SetValue)
	{
		mp_DataStorage = _SetValue.f_Get();
	}

	template <>
	template <>
	inline_always bool CIEEEFloat64::operator == (CIEEEFloat32 const &_SetValue) const noexcept
	{
		return mp_DataStorage == _SetValue.f_Get();
	}

	template <>
	template <>
	inline_always COrdering_Partial CIEEEFloat64::operator <=> (CIEEEFloat32 const &_SetValue) const noexcept
	{
		return mp_DataStorage <=> _SetValue.f_Get();
	}

	template <>
	template <>
	inline_always bool CIEEEFloat32::operator == (CIEEEFloat64 const &_SetValue) const noexcept
	{
		return mp_DataStorage == _SetValue.f_Get();
	}

	template <>
	template <>
	inline_always COrdering_Partial CIEEEFloat32::operator <=> (CIEEEFloat64 const &_SetValue) const noexcept
	{
		return mp_DataStorage <=> _SetValue.f_Get();
	}

#endif

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Return by value operators
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::operator + (CIEEEFloat64 const &_Value) const
	{
		return mp_DataStorage + _Value.mp_DataStorage;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::operator - (CIEEEFloat64 const &_Value) const
	{
		return mp_DataStorage - _Value.mp_DataStorage;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::operator * (CIEEEFloat64 const &_Value) const
	{
		return mp_DataStorage * _Value.mp_DataStorage;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::operator / (CIEEEFloat64 const &_Value) const
	{
		return mp_DataStorage / _Value.mp_DataStorage;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::operator - () const
	{
		return -mp_DataStorage;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Return by reference operators
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 &CIEEEFloat64::operator += (CIEEEFloat64 const &_Value)
	{
		mp_DataStorage += _Value.mp_DataStorage;
		return *this;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 &CIEEEFloat64::operator -= (CIEEEFloat64 const &_Value)
	{
		mp_DataStorage -= _Value.mp_DataStorage;
		return *this;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 &CIEEEFloat64::operator /= (CIEEEFloat64 const &_Value)
	{
		mp_DataStorage /= _Value.mp_DataStorage;
		return *this;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 &CIEEEFloat64::operator *= (CIEEEFloat64 const &_Value)
	{
		mp_DataStorage *= _Value.mp_DataStorage;
		return *this;
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Trigomethric
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Sin() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Sin();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Sin(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Cos() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Cos();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Cos(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Tan() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Tan();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Tan(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_SinH() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_SinH();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_SinH(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_CosH() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_CosH();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_CosH(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_TanH() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_TanH();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_TanH(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_ArcSin() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_ArcSin();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_ArcSin(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_ArcCos() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_ArcCos();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_ArcCos(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_ArcTan() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_ArcTan();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_ArcTan(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_ArcTan(CIEEEFloat64 const &_Source) const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_ArcTan(CEmulatedFloat(_Source));
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_ArcTan(mp_DataStorage, _Source.mp_DataStorage);
		}
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Logarithm and exponent
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_ExpN() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_ExpN();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_ExpN(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_LogN() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_LogN();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_LogN(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Exp10() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Exp10();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Exp10(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Log10() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Log10();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Log10(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Exp2() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Exp2();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Exp2(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Log2() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Log2();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Log2(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Exp(CIEEEFloat64 const &_Base) const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Exp(CEmulatedFloat(_Base));
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Exp(mp_DataStorage, _Base.mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Log(CIEEEFloat64 const &_Base) const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Log(CEmulatedFloat(_Base));
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Log(mp_DataStorage, _Base.mp_DataStorage);
		}
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Power
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Sqrt() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Sqrt();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Sqrt(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Sqr() const
	{
		return (mp_DataStorage) * (mp_DataStorage);
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Pow(CIEEEFloat64 const &_Power) const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Pow(CEmulatedFloat(_Power));
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Pow(mp_DataStorage, _Power.mp_DataStorage);
		}
	}

	/************************************************************************************************\
	||¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯¯||
	|| Integer functions
	||______________________________________________________________________________________________||
	\************************************************************************************************/

	template <> DMibFloatConstexpr inline_small CIEEEFloat64::CInteger CIEEEFloat64::f_ToInt() const
	{
		pfp64 ToLoad = mp_DataStorage;
		return (CIEEEFloat64::CInteger)ToLoad;
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64::CUnsignedInteger CIEEEFloat64::f_ToUnsignedInt() const
	{
		pfp64 ToLoad = mp_DataStorage;

		return (CIEEEFloat64::CUnsignedInteger)ToLoad;
	}

#if !defined(DCompiler_MSVC)
	// On arm64 the round builtin handles ties away from zero in any rounding mode. The addition on other targets
	// requires round-to-nearest and a separately rounded input. Fusing it with a preceding multiply can change a tie.
	template <> DMibFloatConstexpr inline_small CIEEEFloat64::CInteger CIEEEFloat64::f_ToIntRound() const
	{
#	if DMibFloatConstexprEnabled
		if_consteval
		{
			return CEmulatedFloat(*this).f_ToIntRound();
		}
		else
#	endif
		{
#	if defined(DArchitecture_arm64) || defined(DArchitecture_arm64e)
			return static_cast<CInteger>(__builtin_round(mp_DataStorage));
#	else
			return static_cast<CInteger>(mp_DataStorage + __builtin_copysign(fsp_RoundAddend().mp_DataStorage, mp_DataStorage));
#	endif
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64::CUnsignedInteger CIEEEFloat64::f_ToUnsignedIntRound() const
	{
#	if DMibFloatConstexprEnabled
		if_consteval
		{
			return CEmulatedFloat(*this).f_ToUnsignedIntRound();
		}
		else
#	endif
		{
#	if defined(DArchitecture_arm64) || defined(DArchitecture_arm64e)
			return static_cast<CUnsignedInteger>(__builtin_round(mp_DataStorage));
#	else
			return static_cast<CUnsignedInteger>(mp_DataStorage + fsp_RoundAddend().mp_DataStorage);
#	endif
		}
	}
#endif

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Floor() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Floor();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Floor(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Ceil() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Ceil();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Ceil(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Abs() const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Abs();
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Abs(mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small CIEEEFloat64 CIEEEFloat64::f_Mod(TCFloat const &_Modulu) const
	{
#if DMibFloatConstexprEnabled
		if_consteval
		{
			CEmulatedFloat Temp(*this);
			Temp.f_Mod(CEmulatedFloat(_Modulu));
			return Temp;
		}
		else
#endif
		{
			return NSys::NNumeric::fg_Mod(mp_DataStorage, _Modulu.mp_DataStorage);
		}
	}

	template <> DMibFloatConstexpr inline_small bool CIEEEFloat64::operator == (CIEEEFloat64 const &_Value) const noexcept
	{
		return mp_DataStorage == _Value.mp_DataStorage;
	}

	template <> DMibFloatConstexpr inline_small COrdering_Partial CIEEEFloat64::operator <=> (CIEEEFloat64 const &_Value) const noexcept
	{
		return mp_DataStorage <=> _Value.mp_DataStorage;
	}
}
