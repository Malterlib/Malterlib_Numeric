// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NNumeric
{
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_AssignRoundUp
		(
			TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_SetValue
		)
	{
		using COtherFloat = TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>;
		COtherFloat Other = _SetValue;

		auto SignBits = fg_Convert<CInteger>(Other.f_GetSignBits());

		constexpr CInteger c_ExponentMaxNeg = -((CInteger(1) << (aint)(mc_ExponentBits - 1)) - CInteger(1));
		constexpr CInteger c_ExponentMax = fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits);

		TCFloat EndMul = fs_One();
		CInteger ExponentBits;
		if (Other.f_GetExponentBits() == 0) // Check for denormalized and 0.0
			ExponentBits = fg_Convert<CInteger>(0);
		else
		{
			typename COtherFloat::CInteger Exponent = Other.f_GetExponent();

			if (fg_Convert<CInteger>(Exponent) >= c_ExponentMax)
			{
				*this = fs_Inf();
				return;
			}
			else if (fg_Convert<CInteger>(Exponent) <= c_ExponentMaxNeg)
			{
				CInteger ExpDiff = fg_Convert<CInteger>(Exponent) - c_ExponentMaxNeg - 1;
				if (ExpDiff < c_ExponentMaxNeg + 1)
				{
					*this = fs_Zero();
					return;
				}
				// Set denormalized
				ExponentBits = CInteger(1);
				EndMul.f_SetAllBits(0, fs_GetExponentBits(ExpDiff), 0);
			}
			else
				ExponentBits = fs_GetExponentBits(fg_Convert<CInteger>(Exponent));
		}

		if (uaint(COtherFloat::mc_MantissaBits) > uaint(mc_MantissaBits))
		{
			uaint nBits = (uaint(COtherFloat::mc_MantissaBits) - uaint(mc_MantissaBits));
			typename COtherFloat::CInteger Temp = Other.f_GetMantissaBits() + ((typename COtherFloat::CInteger(1) << nBits) - 1);
			typename COtherFloat::CInteger Largest = typename COtherFloat::CInteger(1) << uaint(COtherFloat::mc_MantissaBits);
			if (Temp >= Largest)
			{
				CInteger Exponent = f_GetExponent() + CInteger(1);
				if (Exponent >= c_ExponentMax)
				{
					*this = fs_Inf();
					return;
				}
				ExponentBits = fs_GetExponentBits(Exponent);
			}
			Temp >>= nBits;
			f_SetAllBits(SignBits, ExponentBits, fg_Convert<CInteger>(Temp));
		}
		else
		{
			uaint nBits = (uaint(mc_MantissaBits) - uaint(COtherFloat::mc_MantissaBits));
			f_SetAllBits(SignBits, ExponentBits, fg_Convert<CInteger>(Other.f_GetMantissaBits()) << nBits);
		}

		*this *= EndMul;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatInlineS void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Assign
		(
			TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_SetValue
		)
	{
		using COtherFloat = TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>;
		COtherFloat Other = _SetValue;

		auto SignBits = fg_Convert<CInteger>(Other.f_GetSignBits());

		using CLargestInteger = NTraits::TCLargestType<CInteger, typename COtherFloat::CInteger>;

		constexpr CLargestInteger c_ExponentBias = fg_PowerOfTwoMinusOne<CLargestInteger>(mc_ExponentBits - 1);
		constexpr CLargestInteger c_ExponentMax = fg_PowerOfTwoMinusOne<CLargestInteger>(mc_ExponentBits) - c_ExponentBias;

		// This bound leaves room for exponent arithmetic in CInteger while retaining values that can round up to the smallest subnormal.
		constexpr CLargestInteger c_ExponentMin = -(CLargestInteger(1) << (uaint(sizeof(CInteger) * 8 - 2)));

		typename COtherFloat::CInteger OtherExponent;
		typename COtherFloat::CInteger OtherMantissa;
		Other.f_GetNormalized(OtherExponent, OtherMantissa);

		TCFloat EndMul = fs_One();
		if (Other.f_GetMantissaBits() == 0 && Other.f_GetExponentBits() == 0) // Check for 0.0
		{
			f_SetAllBits(SignBits, fg_Convert<CInteger>(0), fg_Convert<CInteger>(0));
			return;
		}
		else
		{
			if (!Other.f_IsInvalid())
			{
				CLargestInteger Exponent = fg_Convert<CLargestInteger>(OtherExponent);

				if (Exponent >= c_ExponentMax)
				{
					f_SetAllBits(SignBits, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), 0);

					return;
				}
				else if (Exponent < c_ExponentMin)
				{
					// Below half the smallest subnormal
					f_SetAllBits(SignBits, 0, 0);

					return;
				}
			}
			else if (Other.f_IsInfinity())
			{
				f_SetAllBits(SignBits, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), 0);
				return;
			}
			else
			{
				// A change in sign, exponent or mantissa width quiets a signaling NaN. A change in padding alone preserves the quiet bit.
				CInteger Payload;

				if constexpr (uaint(COtherFloat::mc_MantissaBits) > uaint(mc_MantissaBits))
					Payload = fg_Convert<CInteger>(Other.f_GetMantissaBits() >> (uaint(COtherFloat::mc_MantissaBits) - uaint(mc_MantissaBits)));
				else
					Payload = fg_Convert<CInteger>(Other.f_GetMantissaBits()) << (uaint(mc_MantissaBits) - uaint(COtherFloat::mc_MantissaBits));

				if constexpr (COtherFloat::mc_SignBits != mc_SignBits || COtherFloat::mc_ExponentBits != mc_ExponentBits || COtherFloat::mc_MantissaBits != mc_MantissaBits)
					Payload |= CInteger(1) << aint(mc_MantissaBits - 1);

				f_SetAllBits(SignBits, fg_PowerOfTwoMinusOne<CInteger>(mc_ExponentBits), Payload);

				return;
			}
		}

		if (uaint(COtherFloat::mc_MantissaBits) > uaint(mc_MantissaBits))
		{
			uaint nBits = (uaint(COtherFloat::mc_MantissaBits) - uaint(mc_MantissaBits));
			uaint nBitsLost = 0;
			if constexpr (uaint(COtherFloat::mc_MantissaBits) > uaint(sizeof(CDoubleInteger) * 8 - 1))
				nBitsLost = uaint(COtherFloat::mc_MantissaBits) - uaint(sizeof(CDoubleInteger) * 8 - 1);

			CDoubleUnsignedInteger Mantissa = fg_Convert<CDoubleUnsignedInteger>(OtherMantissa >> nBitsLost);

			if constexpr (uaint(COtherFloat::mc_MantissaBits) > uaint(sizeof(CDoubleInteger) * 8 - 1))
			{
				if (typename COtherFloat::CInteger((OtherMantissa >> nBitsLost) << nBitsLost) != OtherMantissa)
					Mantissa |= CDoubleUnsignedInteger(1); // A nonzero discarded tail distinguishes a value above halfway from a tie
			}

			f_SetAllRound(fg_Convert<CInteger>(Other.f_GetSignBits()), fg_Convert<CInteger>(OtherExponent), Mantissa, nBits - nBitsLost);
		}
		else
		{
			uaint nBits = (uaint(mc_MantissaBits) - uaint(COtherFloat::mc_MantissaBits));
			f_SetAllRound(fg_Convert<CInteger>(Other.f_GetSignBits()), fg_Convert<CInteger>(OtherExponent), fg_Convert<CDoubleUnsignedInteger>(OtherMantissa) << nBits, 0);
		}

		*this *= EndMul;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator = (TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_SetValue)
		-> TCFloat &
	{
		f_Assign(_SetValue);
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatInlineS TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::TCFloat
		(
			TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_SetValue
		)
	{
		f_Assign(_SetValue);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CInteger>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fs_FromInt(tf_CInteger const &_Int)
		-> TCFloat
	{
		TCFloat Ret;
		Ret.f_FromInt(_Int);
		return Ret;
	}

	// Map native integers and enum values to Malterlib integers of the same width and signedness before taking the magnitude.
	// This bypasses overloaded enum operators and supplies an unsigned counterpart for types such as wchar_t. Borrow TCInt inputs.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CInteger>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fsp_GetInteger(tf_CInteger const &_Int)
		-> decltype(auto)
	{
		if constexpr (NTraits::cIsEnum<tf_CInteger>)
		{
			auto const Integer = fsp_GetInteger(static_cast<NTraits::TCEnumUnderlyingType<tf_CInteger>>(_Int));

			return Integer;
		}
		else if constexpr (NTraits::cIsInteger<tf_CInteger> && !NMib::NPrivate::gc_bIsTCInt<NTraits::TCRemoveQualifiers<tf_CInteger>>)
		{
			using CSigned = NTraits::TCIntFromSize<sizeof(tf_CInteger)>;

			return static_cast<TCConditional<NTraits::cIsSigned<tf_CInteger>, CSigned, NTraits::TCUnsigned<CSigned>>>(_Int);
		}
		else
			return (_Int);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CInteger>
	DMibFloatConstexpr void TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_FromInt(tf_CInteger const &_Int)
	{
		auto const &Value = fsp_GetInteger(_Int);
		using CMagnitude = NTraits::TCUnsigned<NTraits::TCRemoveReferenceAndQualifiers<decltype(Value)>>;
		using CLargestInteger = NTraits::TCUnsigned<NTraits::TCIntFromSizeLarger<fg_MaxConstexpr(sizeof(CInteger), sizeof(Value))>>;

		// To represent the magnitude of the minimum signed TCInt, TCUnsigned must map its upper part to an unsigned type.
		bool const bNegative = Value < 0;
		CInteger const Sign = bNegative ? CInteger(1) : CInteger(0);
		CLargestInteger const Int = bNegative ? fg_Convert<CLargestInteger>(CMagnitude(CMagnitude(0) - CMagnitude(Value))) : fg_Convert<CLargestInteger>(Value);

		if (Int == 0)
		{
			*this = fs_Zero();

			return;
		}

		aint const iHighestBit = fg_GetHighestBitSetNoZero(Int);

		// Clamp before conversion to CInteger so an oversized exponent still rounds to infinity.
		constexpr aint c_LargestExponent = sizeof(CInteger) < sizeof(aint) ? aint(TCLimitsInt<CInteger>::mc_Max) : TCLimitsInt<aint>::mc_Max;
		CInteger const Exponent = fg_Convert<CInteger>(fg_Min(iHighestBit, c_LargestExponent));

		if (iHighestBit <= mc_MantissaBits)
		{
			f_SetAllRound(Sign, Exponent, fg_Convert<CDoubleUnsignedInteger>(Int) << (mc_MantissaBits - iHighestBit), 0);

			return;
		}

		// Keep the halfway bit and a sticky bit to distinguish a tie from a value just above it.
		constexpr aint c_ExtraBits = 2;
		aint const nShift = iHighestBit - (mc_MantissaBits + c_ExtraBits);
		CDoubleUnsignedInteger Mantissa;

		if (nShift > 0)
		{
			CLargestInteger const Shifted = Int >> nShift;
			Mantissa = fg_Convert<CDoubleUnsignedInteger>(Shifted);

			if (CLargestInteger(Shifted << nShift) != Int)
				Mantissa |= CDoubleUnsignedInteger(1);
		}
		else
			Mantissa = fg_Convert<CDoubleUnsignedInteger>(Int) << -nShift;

		f_SetAllRound(Sign, Exponent, Mantissa, c_ExtraBits);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CType>
	DMibFloatInlineS TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::TCFloat
		(
			tf_CType _Value
			, TCEnableIf<NTraits::cIsSame<tf_CType, bool>> *_pDummy
		)
	{
		*this = _Value ? fs_One() : fs_Zero();
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CType>
	DMibFloatInlineS auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::operator = (tf_CType _Value)
		-> TCEnableIf<NTraits::cIsSame<tf_CType, bool>, TCFloat &>
	{
		*this = _Value ? fs_One() : fs_Zero();
		return *this;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator + (NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Value) const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).operator + (COperationType(_Value));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator - (NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Value) const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).operator - (COperationType(_Value));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator * (NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Value) const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).operator * (COperationType(_Value));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator / (NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Value) const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).operator / (COperationType(_Value));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_ArcTan
		(
			NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Source
		)
		const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).f_ArcTan(COperationType(_Source));
	}

	// For x^0 and 1^x, return 1 unless x is a signaling NaN. Test for zero and one after conversion because
	// rounding can produce either value. Check the original x because conversion may have quieted it.
	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <typename tf_CResult, typename tf_CBase, typename tf_CPower>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::fsp_MixedPow
		(
			tf_CBase const &_Base
			, tf_CPower const &_Power
		)
		-> tf_CResult
	{
		auto fOneOrNaN = [](auto const &_Operand) -> tf_CResult
			{
				if (!_Operand.f_IsSNan())
					return tf_CResult::fs_One();

				tf_CResult NaN(_Operand);
				NaN.f_SetMantissaBits(NaN.f_GetMantissaBits() | (typename tf_CResult::CInteger(1) << aint(tf_CResult::mc_MantissaBits - 1)));

				return NaN;
			}
		;

		tf_CResult const &Base = _Base;
		tf_CResult const &Power = _Power;

		if (Power == tf_CResult::fs_Zero())
			return fOneOrNaN(_Base);
		if (Base == tf_CResult::fs_One())
			return fOneOrNaN(_Power);

		return Base.f_Pow(Power);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Exp
		(
			NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Base
		)
		const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		if constexpr
		(
			NTraits::cIsSame<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
		)
		{
			return f_Exp(_Base);
		}
		else
			return fsp_MixedPow<COperationType>(_Base, *this);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Log
		(
			NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Base
		)
		const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).f_Log(COperationType(_Base));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Pow
		(
			NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Power
		)
		const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		if constexpr
		(
			NTraits::cIsSame<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
		)
		{
			return f_Pow(_Power);
		}
		else
			return fsp_MixedPow<COperationType>(*this, _Power);
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr auto TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>::f_Mod
		(
			NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Modulu
		)
		const
		-> NTraits::TCLargestType<TCFloat, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>>
	{
		using COperationType = NTraits::TCLargestType
			<
				TCFloat
				, NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>
			>
		;

		return COperationType(*this).f_Mod(COperationType(_Modulu));
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr bool TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator == (NMib::NNumeric::TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Right) const
		noexcept
	{
		return (*this <=> _Right) == COrdering_Partial::equivalent;
	}

	template <aint t_SignBits, aint t_ExponentBits, aint t_MantissaBits, aint t_PaddingBits, typename t_CImplicitFloat, bool t_bDummyOptimize, typename t_CIntegerStorage>
	template <aint tf_SignBits, aint tf_ExponentBits, aint tf_MantissaBits, aint tf_PaddingBits, typename tf_CImplicitFloat, bool tf_bDummyOptimize, typename tf_CIntegerStorage>
	DMibFloatConstexpr COrdering_Partial TCFloat<t_SignBits, t_ExponentBits, t_MantissaBits, t_PaddingBits, t_CImplicitFloat, t_bDummyOptimize, t_CIntegerStorage>
		::operator <=> (TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage> const &_Right) const noexcept
	{
		if (f_IsNan() || _Right.f_IsNan())
			return COrdering_Partial::unordered;

		using CLeftFloat = TCFloat;
		using CRightFloat = TCFloat<tf_SignBits, tf_ExponentBits, tf_MantissaBits, tf_PaddingBits, tf_CImplicitFloat, tf_bDummyOptimize, tf_CIntegerStorage>;

		using CLeftInteger = typename CLeftFloat::CInteger;
		using CRightInteger = typename CRightFloat::CInteger;
		using CBiggerInteger = TCConditional<sizeof(CLeftInteger) >= sizeof(CRightInteger), CLeftInteger, CRightInteger>;

		CLeftInteger ExponentLeftGet;
		CRightInteger ExponentRightGet;
		CLeftInteger MantissaLeft;
		CRightInteger MantissaRight;
		f_GetNormalized(ExponentLeftGet, MantissaLeft);
		_Right.f_GetNormalized(ExponentRightGet, MantissaRight);

		CBiggerInteger ExponentLeft = fg_Convert<CBiggerInteger>(ExponentLeftGet);
		CBiggerInteger ExponentRight = fg_Convert<CBiggerInteger>(ExponentRightGet);

		CBiggerInteger SignLeft = fg_Convert<CBiggerInteger>(f_GetSign());
		CBiggerInteger SignRight = fg_Convert<CBiggerInteger>(_Right.f_GetSign());

		if (MantissaLeft == 0 && MantissaRight == 0)
			return COrdering_Partial::equivalent;

		if (SignLeft < SignRight)
			return COrdering_Partial::less;
		else if (SignLeft > SignRight)
			return COrdering_Partial::greater;

		if (SignLeft > CBiggerInteger(0))
		{
			if (ExponentLeft < ExponentRight)
				return COrdering_Partial::less;
			else if (ExponentLeft > ExponentRight)
				return COrdering_Partial::greater;

			if constexpr (uaint(CLeftFloat::mc_MantissaBits) > uaint(CRightFloat::mc_MantissaBits))
			{
				uaint nBits = (uaint(CLeftFloat::mc_MantissaBits) - uaint(CRightFloat::mc_MantissaBits));
				CLeftInteger LeftMantissa = MantissaLeft;
				CLeftInteger RightMantissa = CLeftFloat::CInteger(MantissaRight) << nBits;

				if (LeftMantissa < RightMantissa)
					return COrdering_Partial::less;
				else if (LeftMantissa > RightMantissa)
					return COrdering_Partial::greater;
			}
			else
			{
				uaint nBits = (uaint(CRightFloat::mc_MantissaBits) - uaint(CLeftFloat::mc_MantissaBits));
				CRightInteger LeftMantissa = CRightInteger(MantissaLeft) << nBits;
				CRightInteger RightMantissa = MantissaRight;

				if (LeftMantissa < RightMantissa)
					return COrdering_Partial::less;
				else if (LeftMantissa > RightMantissa)
					return COrdering_Partial::greater;
			}
		}
		else
		{
			if (ExponentLeft > ExponentRight)
				return COrdering_Partial::less;
			else if (ExponentLeft < ExponentRight)
				return COrdering_Partial::greater;

			if constexpr (uaint(CLeftFloat::mc_MantissaBits) > uaint(CRightFloat::mc_MantissaBits))
			{
				uaint nBits = (uaint(CLeftFloat::mc_MantissaBits) - uaint(CRightFloat::mc_MantissaBits));
				CLeftInteger LeftMantissa = MantissaLeft;
				CLeftInteger RightMantissa = CLeftInteger(MantissaRight) << nBits;

				if (LeftMantissa > RightMantissa)
					return COrdering_Partial::less;
				else if (LeftMantissa < RightMantissa)
					return COrdering_Partial::greater;
			}
			else
			{
				uaint nBits = (uaint(CRightFloat::mc_MantissaBits) - uaint(CLeftFloat::mc_MantissaBits));
				CRightInteger LeftMantissa = CRightInteger(MantissaLeft) << nBits;
				CRightInteger RightMantissa = MantissaRight;

				if (LeftMantissa > RightMantissa)
					return COrdering_Partial::less;
				else if (LeftMantissa < RightMantissa)
					return COrdering_Partial::greater;
			}
		}

		return COrdering_Partial::equivalent;
	}
}
