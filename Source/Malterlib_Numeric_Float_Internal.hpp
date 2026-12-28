// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NNumeric
{
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::CInternalFloat()
	{
		*this = fs_Zero();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_LogE_2() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat Temp = fs_Two();
				Temp.f_LogNFull();
				return Temp;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Log2_E() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat Temp = fs_One();
				Temp.f_Div(fs_LogE_2());
				return Temp;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_LogE_10() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat Temp;
				Temp.f_FromInt(10);
				Temp.f_LogN();
				return Temp;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Log10_E() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat Temp = fs_One();
				Temp.f_Div(fs_LogE_10());
				return Temp;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Log2_10() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat Temp;
				Temp.f_FromInt(10);
				Temp.f_Log2();
				return Temp;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Log10_2() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat Temp = fs_One();
				Temp.f_Div(fs_Log2_10());
				return Temp;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_EulersNumber() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat StaticRet;
				CInternalFloat Temp = fs_One();
				CInternalFloat Div = fs_One();
				CInternalFloat Temp2 = fs_Zero();
				CInternalFloat Prev = Temp2;
				CSignedMantissa Current = 1;

				while (!Prev.f_AlmostEqual(Temp, 0))
				{
					Prev = Temp;
					Temp2 = fs_One();
					Temp2.f_Div(Div);
					Temp.f_Add(Temp2);
					++Current;
					Div.f_Mul(CInternalFloat::fs_FromInt(Current));
				}
				StaticRet = Temp;

				return StaticRet;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Euler() -> CInternalFloat
	{
		static auto s_Value = []
			{
				// Calculate Euler with Kluyver's series
#if 0

				CInternalFloat Result = fs_Zero();
				CInternalFloat Prev = fs_One();

				CSignedMantissa k = 1;
				CInternalFloat Ak = fs_Half();
				CInternalFloat Temp = fs_Zero();
				CInternalFloat Temp2 = fs_Zero();
				CInternalFloat Temp3 = fs_Zero();
				CInternalFloat Temp4 = fs_Zero();
				CInternalFloat TempSum = fs_Zero();

				umint const kMax = 2000;
				CInternalFloat *kHist = DMibNew CInternalFloat[kMax];
				kHist[0] = fs_Half();

				while (!Prev.f_AlmostEqual(Result, 0) && k < kMax)
				{
					Prev = Result;
					Temp4 = Ak;
					Temp2.f_FromInt(k);
					Temp3.f_FromInt(k + 1);
					Temp2.Mul(Temp3);
					Temp4.Div(Temp2);
					Result.Add(Temp4);

					++k;

					Temp2 = fs_One();
					Temp3.f_FromInt(k + 1);
					Temp2.Div(Temp3);

					TempSum = fs_Zero();
					for (CSignedMantissa i = 1; i < k; ++i)
					{
						Temp3.f_FromInt(fg_Convert<CSignedMantissa>(k - i));
						Temp4.f_FromInt(fg_Convert<CSignedMantissa>(i * (i + 1)));
						Temp3.Div(Temp4);
						Temp3.Mul(kHist[k - i - 1]);
						TempSum.Add(Temp3);
					}

					Temp2.Mul(TempSum);

					Ak = Temp2;
					kHist[k - 1] = Ak;
				}

				delete [] kHist;

				Result.Add(fs_One());
				Result.Sub(fs_LogE_2());

				return Result;
#else
				CInternalFloat Result = fs_Zero();
				CInternalFloat ResultSum = fs_Zero();
				CInternalFloat Prev = fs_One();

				aint iTerm = 1;
				CInternalFloat Ak = fs_Half();
				CInternalFloat Temp = fs_Zero();
				CInternalFloat Temp2 = fs_Zero();
				CInternalFloat Temp3 = fs_Zero();
				CInternalFloat Temp4 = fs_Zero();
				CInternalFloat TempSum = fs_Zero();

				aint nShift = 16;

				CInternalFloat Sum;
				CInternalFloat Sum2 = fs_One();
				for (aint iHarmonic = 1; iHarmonic < nShift; ++iHarmonic)
				{
					Temp = fs_One();
					Temp2.f_FromInt(iHarmonic);
					Sum2.f_Mul(Temp2);
					Temp.f_Div(Temp2);
					Sum.f_Add(Temp);
				}

				aint const MaxTerms = 2000;
				CInternalFloat *pHistory = DMibNew CInternalFloat[MaxTerms];
				pHistory[0] = fs_Half();

				CInternalFloat StaticRet;

				while (!Prev.f_AlmostEqual(Result, 0) && iTerm < MaxTerms)
				{
					Prev = Result;
					Temp4 = Ak;
					Temp2.f_FromInt(iTerm);
					for (aint iFactor = 1; iFactor < nShift; ++iFactor)
					{
						Temp3.f_FromInt(iTerm + iFactor);
						Temp2.f_Mul(Temp3);
					}
					Temp4.f_Div(Temp2);
					ResultSum.f_Add(Temp4);

					Result = ResultSum;
					Result.f_Mul(Sum2);
					Temp.f_FromInt(nShift);
					Temp.f_LogN();
					Temp2 = Sum;
					Temp2.f_Sub(Temp);
					Result.f_Add(Temp2);

					++iTerm;

					Temp2 = fs_One();
					Temp3.f_FromInt(iTerm + 1);
					Temp2.f_Div(Temp3);

					TempSum = fs_Zero();
					for (aint iPrevious = 1; iPrevious < iTerm; ++iPrevious)
					{
						Temp3.f_FromInt(iTerm - iPrevious);
						Temp4.f_FromInt(iPrevious * (iPrevious + 1));
						Temp3.f_Div(Temp4);
						Temp3.f_Mul(pHistory[iTerm - iPrevious - 1]);
						TempSum.f_Add(Temp3);
					}

					Temp2.f_Mul(TempSum);

					Ak = Temp2;
					pHistory[iTerm - 1] = Ak;
				}

				delete [] pHistory;

				StaticRet = Result;
				return StaticRet;
#endif
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_GoldenRatio() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat StaticRet;
				CInternalFloat Temp = CInternalFloat::fs_FromInt(5);
				Temp.f_Sqrt();
				Temp.f_Add(fs_One());
				Temp.f_Mul(fs_Half());
				StaticRet = Temp;
				return StaticRet;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Pi() -> CInternalFloat
	{
		static auto s_Value = []
			{
				// PI = 16 * atan(1/5) - 4 * atan(1/239)

				CInternalFloat StaticRet;
				CInternalFloat Temp = fs_One();
				CInternalFloat Temp2 = CInternalFloat::fs_FromInt(5);
				Temp.f_Div(Temp2);
				Temp.f_ATan();
				Temp2 = CInternalFloat::fs_FromInt(16);
				Temp.f_Mul(Temp2);
				Temp2 = fs_One();
				CInternalFloat Temp3 = CInternalFloat::fs_FromInt(239);
				Temp2.f_Div(Temp3);
				Temp2.f_ATan();
				Temp3 = CInternalFloat::fs_FromInt(4);
				Temp2.f_Mul(Temp3);
				Temp.f_Sub(Temp2);
				StaticRet = Temp;
				return StaticRet;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_Sqrt2() -> CInternalFloat
	{
		static auto s_Value = []
			{
				CInternalFloat StaticRet;
				CInternalFloat Temp = fs_Two();
				Temp.f_Sqrt();
				StaticRet = Temp;
				return StaticRet;
			}
			()
		;
		return s_Value;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::CInternalFloat
		(
			TCFloat const &_Source
		)
	{
		*this = _Source;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_GetSharedMantissa
		(
			CInternalFloat const &_Other
			, CMantissa &o_OtherMantissa
			, umint &o_nMantissaBits
		)
		-> CMantissa
	{
		umint MantissaBits = m_MantissaBits;
		if (_Other.m_MantissaBits > MantissaBits)
		{
			umint Diff = _Other.m_MantissaBits - MantissaBits;
			o_nMantissaBits = _Other.m_MantissaBits;
			o_OtherMantissa = _Other.m_Mantissa;
			return m_Mantissa << Diff;
		}
		else if (_Other.m_MantissaBits < MantissaBits)
		{
			umint Diff = MantissaBits - _Other.m_MantissaBits;
			o_nMantissaBits = MantissaBits;
			o_OtherMantissa = _Other.m_Mantissa << Diff;
			return m_Mantissa;
		}
		else
		{
			o_nMantissaBits = MantissaBits;
			o_OtherMantissa = _Other.m_Mantissa;
			return m_Mantissa;
		}
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::CInternalFloat::operator = (TCFloat const &_Source)
		-> CInternalFloat &
	{
		CExponent Exponent = _Source.f_GetExponent();
		CSignedMantissa Mantissa = _Source.f_GetMantissa();
		f_SetAllRound(_Source.f_GetSignBits(), Exponent, Mantissa, mc_MantissaBits);
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_AlmostEqual
		(
			CInternalFloat const &_Value
			, int _nBits
		)
		noexcept
	{
		if (m_Mantissa == 0 && _Value.m_Mantissa == 0)
			return true;

		if (m_Sign != _Value.m_Sign)
			return false;
		if (m_Exponent != _Value.m_Exponent)
			return false;

		umint nMantissaBits;
		CMantissa Mantissa1;
		CMantissa Mantissa0 = f_GetSharedMantissa(_Value, Mantissa1, nMantissaBits);
		CMantissa MantissaDiff;
		if (Mantissa0 > Mantissa1)
			MantissaDiff = Mantissa0 - Mantissa1;
		else if (Mantissa0 < Mantissa1)
			MantissaDiff = Mantissa1 - Mantissa0;
		else
			return true;

		if (_nBits >= int(sizeof(CMantissa) * 8))
			return true;

		if (MantissaDiff > (CMantissa(1) << fg_Max(_nBits, 0)) - CMantissa(1))
			return false;

		return true;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_SetAllRound
		(
			CInteger const &_Sign
			, CExponent const &_Exponent
			, CMantissa const &_Mantissa
			, aint _nMantissaBits
		)
	{
		CExponent Exponent = _Exponent;
		CMantissa Mantissa = _Mantissa;
		if (Mantissa)
		{
			auto MinMantissa = (CMantissa(1) << (aint)(_nMantissaBits)) - 1;
			while (Mantissa <= MinMantissa)
			{
				--Exponent;
				--_nMantissaBits;
				MinMantissa >>= 1;
			}
			auto MaxMantissa = (CMantissa(1) << (aint)(_nMantissaBits + 1)) - 1;
			while (Mantissa > MaxMantissa)
			{
				++Exponent;

				if (_nMantissaBits >= mc_InternalMaxMantissaBits)
					Mantissa >>= 1; // Internal arithmetic truncates at full precision
				else
				{
					++_nMantissaBits;
					MaxMantissa <<= 1;
				}
			}

			auto MantissaMask = CMantissa(1);
			while ((Mantissa & MantissaMask) != MantissaMask)
			{
				Mantissa >>= 1;
				--_nMantissaBits;
			}
		}

		constexpr CExponent c_ExponentBias = (CExponent(1) << (aint)(mc_InternalExponentBits - 1)) - CExponent(1);
		constexpr CExponent c_MinExponent = -c_ExponentBias;
		constexpr CExponent c_MaxExponent = (CExponent(1) << (aint)(mc_InternalExponentBits)) - c_ExponentBias;

		// Give zero the minimum exponent so it sorts below every nonzero magnitude.
		if (Mantissa == 0)
		{
			Exponent = c_MinExponent;
			_nMantissaBits = 0;
		}

		if (Exponent < c_MinExponent)
		{
			Exponent = c_MinExponent;
			Mantissa = 0;
			_nMantissaBits = 0;
		}
		else if (Exponent >= c_MaxExponent)
		{
			Exponent = c_MaxExponent;
			_nMantissaBits = mc_InternalMaxMantissaBits;
			Mantissa = (CMantissa(1) << (aint)(mc_InternalMaxMantissaBits + 1)) - 1;
		}

		m_Sign = _Sign;
		m_Exponent = Exponent;
		m_Mantissa = Mantissa;
		m_MantissaBits = _nMantissaBits;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Mul
		(
			CInternalFloat const &_Value
		)
	{
		CInteger Sign = m_Sign ^ _Value.m_Sign;
		CExponent Exponent = m_Exponent + _Value.m_Exponent;

		CQuadMantissa Mantissa0 = m_Mantissa;
		CQuadMantissa Mantissa1 = _Value.m_Mantissa;

		umint nTotalMantissaBits = m_MantissaBits + _Value.m_MantissaBits;

		if (nTotalMantissaBits > mc_InternalMaxQuadMantissaBits)
		{
			if (m_MantissaBits > _Value.m_MantissaBits)
			{
				umint Diff = fg_Min(nTotalMantissaBits - mc_InternalMaxQuadMantissaBits, m_MantissaBits - _Value.m_MantissaBits);
				Mantissa0 >>= Diff;
				nTotalMantissaBits -= Diff;
			}
			else if (_Value.m_MantissaBits > m_MantissaBits)
			{
				umint Diff = fg_Min(nTotalMantissaBits - mc_InternalMaxQuadMantissaBits, _Value.m_MantissaBits - m_MantissaBits);
				Mantissa1 >>= Diff;
				nTotalMantissaBits -= Diff;
			}
			if (nTotalMantissaBits > mc_InternalMaxQuadMantissaBits)
			{
				umint Diff = ((nTotalMantissaBits - mc_InternalMaxQuadMantissaBits) + 1) / 2;
				Mantissa0 >>= Diff;
				Mantissa1 >>= Diff;
				nTotalMantissaBits -= Diff * 2;
			}
		}

		CQuadMantissa NewMantissa = Mantissa0 * Mantissa1;
		if (nTotalMantissaBits > mc_InternalMaxMantissaBits)
		{
			NewMantissa >>= nTotalMantissaBits - mc_InternalMaxMantissaBits;
			nTotalMantissaBits = mc_InternalMaxMantissaBits;
		}
		f_SetAllRound(Sign, Exponent, fg_Convert<CMantissa>(NewMantissa), nTotalMantissaBits);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Div
		(
			CInternalFloat const &_Value
		)
	{
		CInteger Sign = m_Sign ^ _Value.m_Sign;
		CExponent Exponent = m_Exponent - _Value.m_Exponent;

		CQuadMantissa Mantissa0 = m_Mantissa;
		CQuadMantissa Mantissa1 = _Value.m_Mantissa;

		if (m_MantissaBits < mc_InternalMaxQuadMantissaBits)
		{
			umint Diff = mc_InternalMaxQuadMantissaBits - m_MantissaBits;
			Mantissa0 <<= Diff;
		}

		umint nDivMantissaBits = _Value.m_MantissaBits;
		if (nDivMantissaBits > mc_InternalHalfQuadMantissaBits)
		{
			umint Diff = nDivMantissaBits - mc_InternalHalfQuadMantissaBits;
			nDivMantissaBits = mc_InternalHalfQuadMantissaBits;
			Mantissa1 >>= Diff;
		}

		CQuadMantissa NewMantissa = Mantissa0 / Mantissa1;
		aint Diff = aint(mc_InternalMaxQuadMantissaBits) - aint(nDivMantissaBits);
		if (Diff > mc_InternalMaxMantissaBits)
		{
			umint Diff2 = Diff - mc_InternalMaxMantissaBits;
			NewMantissa >>= Diff2;
			Diff = mc_InternalMaxMantissaBits;
		}
		f_SetAllRound(Sign, Exponent, fg_Convert<CMantissa>(NewMantissa), Diff);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Add
		(
			CInternalFloat const &_Value
		)
	{
		if (_Value.m_Mantissa == 0)
		{
			if (m_Mantissa == 0 && _Value.m_Sign == 0)
				m_Sign = 0; // The sum of two zeros is negative only when both are negative

			return;
		}

		if (m_Mantissa == 0)
		{
			*this = _Value;

			return;
		}

		CInteger Sign0 = m_Sign;
		CInteger Sign1 = _Value.m_Sign;
		CExponent Exponent0 = m_Exponent;
		CExponent Exponent1 = _Value.m_Exponent;

		umint nMantissaBits;
		CMantissa MantissaGet1;
		CMantissa MantissaGet0 = f_GetSharedMantissa(_Value, MantissaGet1, nMantissaBits);
		if (nMantissaBits < umint(mc_InternalMaxMantissaBits - 1))
		{
			umint Diff = (mc_InternalMaxMantissaBits - 1) - nMantissaBits;
			MantissaGet0 <<= Diff;
			MantissaGet1 <<= Diff;
			nMantissaBits = umint(mc_InternalMaxMantissaBits - 1);
		}

		bool const bFirstLarger = Exponent0 > Exponent1;
		CExponent Exponent = bFirstLarger ? Exponent0 : Exponent1;
		CInteger Sign = bFirstLarger ? Sign0 : Sign1;
		CMantissa const Larger = bFirstLarger ? MantissaGet0 : MantissaGet1;
		CMantissa Smaller = bFirstLarger ? MantissaGet1 : MantissaGet0;

		CExponent const Diff = bFirstLarger ? CExponent(Exponent0 - Exponent1) : CExponent(Exponent1 - Exponent0);

		if (Diff > CExponent(nMantissaBits))
			Smaller = 0;
		else
			Smaller >>= fg_Convert<umint>(Diff);

		// The carry can occupy the sign bit of a signed mantissa.
		CMantissa NewMantissa;

		if ((Sign0 != 0) == (Sign1 != 0))
			NewMantissa = Larger + Smaller;
		else if (Larger >= Smaller)
			NewMantissa = Larger - Smaller;
		else
		{
			NewMantissa = Smaller - Larger;
			Sign = bFirstLarger ? Sign1 : Sign0;
		}

		if (NewMantissa == 0)
		{
			Exponent = 0;
			Sign = 0;
		}

		f_SetAllRound(Sign, Exponent, NewMantissa, nMantissaBits);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Sub
		(
			CInternalFloat const &_Value
		)
	{
		CInternalFloat Temp = _Value;
		Temp.m_Sign = !Temp.m_Sign;
		f_Add(Temp);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_ATan()
	{
		CInternalFloat Result = *this;
		CInternalFloat Squared = Result;
		Squared.f_Mul(Result);

		CInternalFloat Term = Result;
		CInternalFloat Two = TCFloat::fs_Two();
		CInternalFloat Temp = TCFloat::fs_Zero();
		constexpr CExponent c_ExponentBias = (CExponent(1) << (aint)(mc_InternalExponentBits - 1)) - CExponent(1);
		constexpr CExponent c_MinExponent = -c_ExponentBias;

		CInternalFloat Divisor = TCFloat::fs_One();
		CInternalFloat LastResult = fs_Inf();
		while ((Term.m_Mantissa != 0 || Term.m_Exponent != c_MinExponent) && !Result.f_AlmostEqual(LastResult, 0))
		{
			LastResult = Result;

			Divisor.f_Add(Two);
			Term.f_Mul(Squared);
			Temp = Term;
			Temp.f_Div(Divisor);
			Result.f_Sub(Temp);

			Divisor.f_Add(Two);
			Term.f_Mul(Squared);
			Temp = Term;
			Temp.f_Div(Divisor);
			Result.f_Add(Temp);
		}
		*this = Result;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Remainder()
	{
		if (m_Exponent >= CExponent(m_MantissaBits))
			f_SetAllRound(m_Sign, CExponent(0), CMantissa(0), 0); // Keep the sign of an integral input
		else
		{
			if (m_Exponent >= 0)
			{
				m_Mantissa &= DMibBitRangeOne(0, m_MantissaBits - (fg_Convert<aint>(m_Exponent) + 1), CMantissa(1));
				m_Mantissa <<= fg_Convert<aint>((m_Exponent + 1));
				if (m_Mantissa != 0)
				{
					m_Exponent = -1;
					while ((m_Mantissa < (CMantissa(1) << (aint)(m_MantissaBits))) != 0)
					{
						m_Mantissa <<= 1;
						--m_Exponent;
					}
				}
				else
					f_SetAllRound(m_Sign, CExponent(0), CMantissa(0), 0);
			}
		}
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_ToInt
		(
			bool &o_bOverflow
		)
		-> CSignedMantissa
	{
		o_bOverflow = false;

		if (m_Exponent < 0)
			return 0;

		// The minimum signed integer is representable even though its magnitude exceeds the signed maximum.
		constexpr aint c_HighestBit = sizeof(CMantissa) * 8 - 1;

		if (m_Sign != 0 && m_Exponent == CExponent(c_HighestBit) && m_Mantissa == CMantissa(1) << m_MantissaBits)
			return TCLimitsInt<CSignedMantissa>::mc_Min;

		// Clamp before narrowing to aint so an overflowing exponent still triggers the overflow check.
		aint Exp = fg_Convert<aint>(fg_Min(m_Exponent, CExponent(aint(sizeof(CMantissa) * 8)))) - aint(m_MantissaBits);
		CSignedMantissa Sign = CSignedMantissa(1) - (m_Sign << 1);

		if (Exp >= 0)
		{
			if (Exp >= aint(sizeof(CMantissa) * 8 - (m_MantissaBits + 1)))
			{
				o_bOverflow = true;
				return TCLimitsInt<CSignedMantissa>::mc_Max;
			}
			CSignedMantissa Ret = (m_Mantissa << Exp);
			if (Ret < 0)
			{
				o_bOverflow = true;
				return TCLimitsInt<CSignedMantissa>::mc_Max;
			}
			return Ret * Sign;
		}
		else
			return (m_Mantissa >> (-Exp)) * Sign;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_FromInt
		(
			CSignedMantissa const &_Int
		)
	{
		aint MantissaBits = sizeof(CSignedMantissa) * 8 - 2;
		CInteger Sign = 0;
		CMantissa Mantissa = fg_Convert<CMantissa>(_Int);

		if (_Int < 0)
		{
			Mantissa = CMantissa(0) - Mantissa; // The magnitude of the minimum signed integer requires an unsigned mantissa
			Sign = 1;
		}

		CExponent Exponent;
		if (Mantissa == 0)
		{
			constexpr CExponent c_ExponentBias = (CExponent(1) << (aint)(mc_InternalExponentBits - 1)) - CExponent(1);
			constexpr CExponent c_MinExponent = -c_ExponentBias;
			Exponent = c_MinExponent;
		}
		else
		{
			auto MinMantissa = CMantissa(1) << (aint)(MantissaBits);

			while (Mantissa < MinMantissa)
			{
				--MantissaBits;
				MinMantissa >>= 1;
			}
			Exponent = MantissaBits;
			MantissaBits = fg_Max(MantissaBits, 0);
		}

		f_SetAllRound(Sign, Exponent, Mantissa, MantissaBits);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::fs_FromInt
		(
			CSignedMantissa const &_Other
		)
		-> CInternalFloat
	{
		CInternalFloat Ret;
		Ret.f_FromInt(_Other);
		return Ret;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_ExpN()
	{
		{
			CInternalFloat Temp = *this;
			Temp.f_Mul(fs_Log2_E());
			Temp.f_Exp2();
			*this = Temp;
		}
		return;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Exp10()
	{
		{
			CInternalFloat Temp = *this;
			Temp.f_Mul(fs_Log2_10());
			Temp.f_Exp2();
			*this = Temp;
		}
		return;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CFloat>
	DMibFloatConstexpr tf_CFloat TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_GetFloat()
	{
		tf_CFloat Temp;
		typename tf_CFloat::CDoubleUnsignedInteger Mantissa = m_Mantissa;
		umint MantissaBits = m_MantissaBits;
		if (MantissaBits < tf_CFloat::mc_MantissaBits)
		{
			Mantissa <<= tf_CFloat::mc_MantissaBits - MantissaBits;
			MantissaBits = tf_CFloat::mc_MantissaBits;
		}

		Temp.f_SetAllRound(m_Sign, typename tf_CFloat::CInteger(m_Exponent), Mantissa, MantissaBits - tf_CFloat::mc_MantissaBits);
		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_GetFloat() -> TCFloat
	{
		TCFloat Temp;
		CDoubleUnsignedInteger Mantissa = m_Mantissa;
		umint MantissaBits = m_MantissaBits;
		if (MantissaBits < mc_MantissaBits)
		{
			Mantissa <<= mc_MantissaBits - MantissaBits;
			MantissaBits = mc_MantissaBits;
		}
		CInteger Exponent;
		if (m_Exponent > CExponent(TCLimitsInt<CInteger>::mc_Max))
			Exponent = TCLimitsInt<CInteger>::mc_Max;
		else if (m_Exponent < -CExponent(TCLimitsInt<CInteger>::mc_Max))
			Exponent = -TCLimitsInt<CInteger>::mc_Max;
		else
			Exponent = CInteger(m_Exponent);
		if (Mantissa == 0)
			Exponent = 0;
		Temp.f_SetAllRound(m_Sign, Exponent, Mantissa, MantissaBits - mc_MantissaBits);

		return Temp;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_LogNFull()
	{
		CInternalFloat ResultCalc = TCFloat::fs_One();
		CInternalFloat Temp = *this;
		CInternalFloat One = TCFloat::fs_One();
		//CInternalFloat Two = TCFloat::fs_Two();
		CInternalFloat Temp2 = *this;

		//y = (x-1) / (x + 1);
		Temp.f_Sub(One);
		Temp2.f_Add(One);

		Temp.f_Div(Temp2);
		CInternalFloat YValue = Temp;
		CInternalFloat YSqr = Temp;
		YSqr.f_Mul(Temp);
		CInternalFloat YMul = YSqr;
		CSignedMantissa DivInt = 3;
		CInternalFloat Y2 = YValue;
		Y2.f_Mul(TCFloat::fs_Two());
		CInternalFloat Prev = TCFloat::fs_Zero();
		CInternalFloat Result = TCFloat::fs_One();

		while (!Result.f_AlmostEqual(Prev, 0))
		{
			Prev = Result;

			Temp = One;

			CInternalFloat TempFromInt;
			TempFromInt.f_FromInt(DivInt);

			Temp.f_Div(TempFromInt);
			Temp.f_Mul(YMul);

			ResultCalc.f_Add(Temp);

			YMul.f_Mul(YSqr);

			DivInt += 2;

			Result = ResultCalc;
		}

		Result.f_Mul(Y2);

		*this = Result;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_LogN()
	{
		CInternalFloat Temp = TCFloat::fs_Zero();
		Temp.m_Mantissa = m_Mantissa;
		Temp.m_Sign = m_Sign;
		Temp.m_Exponent = 0;
		Temp.m_MantissaBits = m_MantissaBits;
		Temp.f_LogNFull();

		f_FromInt(m_Exponent);
		f_Mul(fs_LogE_2());
		f_Add(Temp);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Log10()
	{
		CInternalFloat Temp = TCFloat::fs_Zero();
		Temp.m_Mantissa = m_Mantissa;
		Temp.m_Sign = m_Sign;
		Temp.m_Exponent = 0;
		Temp.m_MantissaBits = m_MantissaBits;
		Temp.f_LogNFull();
		Temp.f_Mul(fs_Log10_E());

		f_FromInt(m_Exponent);
		f_Mul(fs_Log10_2());
		f_Add(Temp);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Log2()
	{
		CExponent Exponent = m_Exponent;
		m_Exponent = 0;
		f_LogNFull();
		f_Mul(fs_Log2_E());
		CInternalFloat Temp;
		Temp.f_FromInt(Exponent);
		f_Add(Temp);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Exp2()
	{
		if (m_Sign != 0)
		{
			CInternalFloat Temp = *this;
			Temp.m_Sign = 0;
			Temp.f_Exp2();
			*this = TCFloat::fs_One();
			f_Div(Temp);
			return;
		}
		CInternalFloat IntegerPart = *this;
		CInternalFloat Temp = *this;

		Temp.f_Remainder();

		Temp.f_Mul(fs_LogE_2());

		CInternalFloat Org = Temp;
		CInternalFloat Result = TCFloat::fs_Zero();

		CInternalFloat Div = fs_Two();
		CInternalFloat Temp2 = fs_Zero();
		CInternalFloat Prev = Div;
		CSignedMantissa Current = 2;
		Temp.f_Mul(Org);

		while (!Prev.f_AlmostEqual(Result, 0))
		{
			Prev = Result;

			Temp2 = Temp;
			Temp2.f_Div(Div);

			Result.f_Add(Temp2);

			Temp.f_Mul(Org);

			++Current;
			Div.f_Mul(CInternalFloat::fs_FromInt(Current));
		}
		Result.f_Add(Org);
		Result.f_Add(TCFloat::fs_One());

		bool bOverflow = false;
		auto ExponentAdd = IntegerPart.f_ToInt(bOverflow);
		// Cap the exponent increase beyond the output range to leave room for subsequent exponent arithmetic.
		Result.m_Exponent += fg_Min(fg_Convert<CExponent>(ExponentAdd), CExponent(CExponent(1) << (mc_InternalExponentBits - 1)));

		*this = Result;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::CInternalFloat::f_Sqrt()
	{
		if (m_Sign != 0)
			*this = fs_NegQNan();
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
		*this = Temp;
	}
}
