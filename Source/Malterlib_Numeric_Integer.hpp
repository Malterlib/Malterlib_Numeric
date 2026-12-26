// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#pragma once

namespace NMib::NNumeric::NPrivate
{
	// Write one 32-bit digit per 32 value bits, least significant first. A partial high digit needs its own slot.
	template <typename tf_CInteger>
	constexpr inline_small void fg_GetDigits(tf_CInteger const &_Value, uint32 *o_pDigits)
	{
		if constexpr
		(
			requires
			{
				requires tf_CInteger::mc_LowerBits % 32 == 0;
			}
		)
		{
			fg_GetDigits(_Value.m_Lower, o_pDigits);
			fg_GetDigits(_Value.m_Upper, o_pDigits + tf_CInteger::mc_LowerBits / 32);
		}
		else
		{
			for (uaint iBit = 0; iBit < uaint(NMib::NPrivate::gc_nBits<tf_CInteger>); iBit += 32)
				o_pDigits[iBit / 32] = uint32(_Value >> iBit);
		}
	}

	// Read the least significant digit first in the layout produced by fg_GetDigits.
	template <typename tf_CInteger>
	constexpr inline_small void fg_SetDigits(tf_CInteger &o_Value, uint32 const *_pDigits)
	{
		if constexpr
		(
			requires
			{
				requires tf_CInteger::mc_LowerBits % 32 == 0;
			}
		)
		{
			fg_SetDigits(o_Value.m_Lower, _pDigits);
			fg_SetDigits(o_Value.m_Upper, _pDigits + tf_CInteger::mc_LowerBits / 32);
		}
		else
		{
			o_Value = tf_CInteger(0);

			for (uaint iBit = 0; iBit < uaint(NMib::NPrivate::gc_nBits<tf_CInteger>); iBit += 32)
				o_Value = tf_CInteger(o_Value | (tf_CInteger(_pDigits[iBit / 32]) << iBit));
		}
	}

	// Knuth's Algorithm D (The Art of Computer Programming, vol. 2), with the least significant 32-bit digit first.
	// The divisor must be nonzero and o_Dividend[tf_nDigits] must be zero. Both input arrays may be overwritten.
	// With tf_bRemainder, leave the remainder in o_Dividend and ignore o_Quotient. Otherwise o_Quotient must be zero on entry.
	template <bool tf_bRemainder, umint tf_nDigits>
	constexpr void fg_DivideDigits(uint32 (&o_Dividend)[tf_nDigits + 1], uint32 (&o_Divisor)[tf_nDigits], uint32 (&o_Quotient)[tf_nDigits])
	{
		umint nDivisor = tf_nDigits;

		while (nDivisor > 1 && o_Divisor[nDivisor - 1] == 0)
			--nDivisor;

		umint nDividend = tf_nDigits;

		while (nDividend > 0 && o_Dividend[nDividend - 1] == 0)
			--nDividend;

		if (nDividend < nDivisor)
			return;

		if (nDivisor == 1)
		{
			uint32 const Divisor = o_Divisor[0];
			uint64 Remainder = 0;

			for (umint iDigit = nDividend; iDigit > 0; --iDigit)
			{
				uint64 const Value = (Remainder << 32) | o_Dividend[iDigit - 1];
				uint64 const Quotient = Value / Divisor;
				Remainder = Value - Quotient * Divisor;
				o_Dividend[iDigit - 1] = 0;

				if constexpr (!tf_bRemainder)
					o_Quotient[iDigit - 1] = uint32(Quotient);
			}

			o_Dividend[0] = uint32(Remainder);

			return;
		}

		// Normalizing the divisor bounds the overestimate of each quotient digit by two.
		uint32 const nShift = uint32(31 - fg_GetHighestBitSet(o_Divisor[nDivisor - 1]));
		auto fShiftUp = [&](uint32 *o_pDigits, umint _nDigits)
			{
				uint64 Carry = 0;

				for (umint iDigit = 0; iDigit < _nDigits; ++iDigit)
				{
					Carry |= uint64(o_pDigits[iDigit]) << nShift;
					o_pDigits[iDigit] = uint32(Carry);
					Carry >>= 32;
				}
			}
		;

		fShiftUp(o_Divisor, nDivisor);
		fShiftUp(o_Dividend, nDividend + 1);

		uint64 const Highest = o_Divisor[nDivisor - 1];
		uint64 const SecondHighest = o_Divisor[nDivisor - 2];

		for (umint iQuotient = nDividend - nDivisor + 1; iQuotient > 0; --iQuotient)
		{
			uint32 *pDividend = o_Dividend + (iQuotient - 1);

			// The next divisor digit can rule out an estimate before the full multiply and subtract.
			uint64 const HighDividend = (uint64(pDividend[nDivisor]) << 32) | pDividend[nDivisor - 1];
			uint64 Digit = HighDividend / Highest;
			uint64 Rest = HighDividend - Digit * Highest;

			while (Digit > 0xffffffff || Digit * SecondHighest > ((Rest << 32) | pDividend[nDivisor - 2]))
			{
				--Digit;
				Rest += Highest;

				if (Rest > 0xffffffff)
					break;
			}

			uint64 Borrow = 0;

			for (umint iDigit = 0; iDigit < nDivisor; ++iDigit)
			{
				uint64 const Product = Digit * o_Divisor[iDigit] + Borrow;
				uint32 const Low = uint32(Product);
				Borrow = (Product >> 32) + (pDividend[iDigit] < Low ? 1 : 0);
				pDividend[iDigit] -= Low;
			}

			bool const bTooLarge = pDividend[nDivisor] < Borrow;
			pDividend[nDivisor] -= uint32(Borrow);

			// A borrow means the estimate was still one too large. Restore one divisor to the partial remainder.
			if (bTooLarge)
			{
				--Digit;
				uint64 Carry = 0;

				for (umint iDigit = 0; iDigit < nDivisor; ++iDigit)
				{
					Carry += uint64(pDividend[iDigit]) + o_Divisor[iDigit];
					pDividend[iDigit] = uint32(Carry);
					Carry >>= 32;
				}

				pDividend[nDivisor] += uint32(Carry);
			}

			if constexpr (!tf_bRemainder)
				o_Quotient[iQuotient - 1] = uint32(Digit);
		}

		if constexpr (tf_bRemainder)
		{
			for (umint iDigit = 0; iDigit < nDivisor; ++iDigit)
				o_Dividend[iDigit] = uint32(((uint64(o_Dividend[iDigit + 1]) << 32) | o_Dividend[iDigit]) >> nShift);
		}
	}
}

namespace NMib::NNumeric
{
	template <typename t_CUpper, typename t_CLower>
	constexpr TCInt<t_CUpper, t_CLower>::TCInt(t_CUpper _Upper, t_CLower _Lower)
		: m_Upper(_Upper)
		, m_Lower(_Lower)
	{
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr TCInt<t_CUpper, t_CLower>::TCInt(t_CLower _Lower)
		: m_Lower(_Lower)
	{
	}

	template <typename t_CUpper, typename t_CLower>
	template <typename tf_CUpper2, typename tf_CLower2>
	constexpr auto TCInt<t_CUpper, t_CLower>::f_GetAsTCInt() const -> TCInt<tf_CUpper2, tf_CLower2>
	{
		if constexpr (TCInt<tf_CUpper2, tf_CLower2>::mc_AllBits <= mc_LowerBits)
		{
			// Less than lower
			return m_Lower;
		}
		else
		{
			using CType = TCInt<tf_CUpper2, tf_CLower2>;
			CType Ret;
			if constexpr (sizeof(tf_CUpper2) > sizeof(TCInt))
			{
				TCConditional<NTraits::cIsSigned<t_CUpper>, NTraits::TCSigned<tf_CUpper2>, tf_CUpper2> Temp{*this};
				Temp >>= CType::mc_LowerBits - 1;
				Temp >>= 1;
				Ret.m_Upper = tf_CUpper2(Temp);
			}
			else
				Ret.m_Upper = tf_CUpper2((((*this) >> uaint(CType::mc_LowerBits - 1) >> uaint(1))));
			if constexpr (sizeof(tf_CLower2) > sizeof(TCInt))
			{
				TCConditional<NTraits::cIsSigned<t_CUpper>, NTraits::TCSigned<tf_CLower2>, tf_CLower2> Temp{*this};
				Ret.m_Lower = tf_CLower2(Temp);
			}
			else
			{
				constexpr TCInt c_LowerMask = fg_BitRange<TCInt>(0, CType::mc_LowerBits - 1);
				Ret.m_Lower = tf_CLower2(((*this) & c_LowerMask));
			}
			return Ret;
		}
	}

	template <typename t_CUpper, typename t_CLower>
	template <typename tf_CInt>
	constexpr TCInt<t_CUpper, t_CLower>::operator tf_CInt () const
	{
		static_assert(NTraits::cIsInteger<tf_CInt>, "Must be an integer type");

		if constexpr (aint(sizeof(tf_CInt) * 8) <= mc_LowerBits)
		{
			// Less than lower
			return tf_CInt(m_Lower);
		}
		else
		{
			tf_CInt Ret;
			using CLargestInt = NTraits::TCLargestType<tf_CInt, t_CUpper>;
			Ret = tf_CInt((CLargestInt(m_Upper) << (fg_Min((umint)mc_LowerBits, sizeof(CLargestInt) * 8) - 1)) << 1);
			Ret = Ret | tf_CInt(m_Lower);
			return Ret;
		}
	}

	template <typename t_CUpper, typename t_CLower>
	template <typename tf_CType>
	constexpr TCInt<t_CUpper, t_CLower>::TCInt(tf_CType const &_Convert, TCEnableIf<NTraits::cIsFundamental<tf_CType> && !NTraits::cIsVolatile<tf_CType>, NPrivate::CDummy &> _Dummy)
		: m_Upper(((_Convert >> (fg_Min((umint)mc_LowerBits, sizeof(tf_CType) * 8) - 1)) >> 1))
		, m_Lower((_Convert & fg_BitRange<tf_CType>(0, fg_Min((umint)mc_LowerBits - 1, sizeof(tf_CType) * 8 - 1))))
	{
	}

	// Read the volatile input once so both parts come from the same value.
	template <typename t_CUpper, typename t_CLower>
	template <typename tf_CType>
		requires (NTraits::cIsFundamental<tf_CType> && NTraits::cIsVolatile<tf_CType>)
	constexpr TCInt<t_CUpper, t_CLower>::TCInt(tf_CType const &_Convert)
		: TCInt(NTraits::TCRemoveQualifiers<tf_CType>(_Convert))
	{
	}

	template <typename t_CUpper, typename t_CLower>
	template <typename tf_CUpper2, typename tf_CLower2>
	constexpr TCInt<t_CUpper, t_CLower>::TCInt(TCInt<tf_CUpper2, tf_CLower2> const &_Other)
	{
		*this = _Other.template f_GetAsTCInt<t_CUpper, t_CLower>();
	}

	template <typename t_CUpper, typename t_CLower>
	template <typename tf_CType>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator = (tf_CType const &_Convert) -> TCInt &
	{
		using CConvert = NTraits::TCRemoveQualifiers<tf_CType>;
		constexpr CConvert c_LowerMask = fg_BitRange<CConvert>(0, fg_Min((umint)mc_LowerBits - 1, sizeof(CConvert) * 8 - 1));
		CConvert const Convert = _Convert; // Both parts must use the same volatile read

		m_Upper = t_CUpper(((Convert >> (fg_Min((umint)mc_LowerBits, sizeof(CConvert) * 8) - 1)) >> 1));
		m_Lower = t_CLower((Convert & c_LowerMask));

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator - () const -> TCInt
	{
		return CConstants::mc_Zero - (*this);
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator + () const -> TCInt
	{
		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator ~ () const -> TCInt
	{
		TCInt Ret;
		Ret.m_Upper = ~m_Upper;
		Ret.m_Lower = ~m_Lower;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr TCInt<t_CUpper, t_CLower>::operator bool () const
	{
		return m_Upper != mc_UpperZero || m_Lower != mc_LowerZero;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator ++ () -> TCInt &
	{
		*this = *this + CConstants::mc_One;
		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator -- () -> TCInt &
	{
		*this = *this - CConstants::mc_One;
		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator ++ (int) -> TCInt
	{
		TCInt Ret = *this;
		++(*this);
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator -- (int) -> TCInt
	{
		TCInt Ret = *this;
		--(*this);
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator + (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret += _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator - (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret -= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator * (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret *= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator / (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret /= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator >> (uaint _Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret >>= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator << (uaint _Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret <<= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator % (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret %= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator & (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret &= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator | (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret |= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator ^ (TCInt const &_Value) const -> TCInt
	{
		TCInt Ret = *this;
		Ret ^= _Value;
		return Ret;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr bool TCInt<t_CUpper, t_CLower>::operator && (TCInt const &_Value) const
	{
		return (m_Upper != mc_UpperZero || m_Lower != mc_LowerZero) && (_Value.m_Upper != mc_UpperZero || _Value.m_Lower != mc_LowerZero);
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr bool TCInt<t_CUpper, t_CLower>::operator || (TCInt const &_Value) const
	{
		return (m_Upper != mc_UpperZero || m_Lower != mc_LowerZero) || (_Value.m_Upper != mc_UpperZero || _Value.m_Lower != mc_LowerZero);
	}

	// The upper sum can overflow before the carry brings it back into range.
	template <typename t_CUpper, typename t_CLower>
	constexpr inline_small void TCInt<t_CUpper, t_CLower>::fp_AddUpper(t_CUpper const &_Value)
	{
		if constexpr (mc_bIsSigned && !NMib::NPrivate::gc_bIsTCInt<t_CUpper>)
			m_Upper = t_CUpper(NTraits::TCUnsigned<t_CUpper>(m_Upper) + NTraits::TCUnsigned<t_CUpper>(_Value));
		else
			m_Upper += _Value;
	}

	// The upper difference can overflow before the borrow brings it back into range.
	template <typename t_CUpper, typename t_CLower>
	constexpr inline_small void TCInt<t_CUpper, t_CLower>::fp_SubtractUpper(t_CUpper const &_Value)
	{
		if constexpr (mc_bIsSigned && !NMib::NPrivate::gc_bIsTCInt<t_CUpper>)
			m_Upper = t_CUpper(NTraits::TCUnsigned<t_CUpper>(m_Upper) - NTraits::TCUnsigned<t_CUpper>(_Value));
		else
			m_Upper -= _Value;
	}

	// Preserve the bit pattern for multiplication. Division needs the unsigned magnitude instead.
	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::fp_GetUnsigned() const -> CUnsignedInt
	{
		return CUnsignedInt(NTraits::TCUnsigned<t_CUpper>(m_Upper), m_Lower);
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr void TCInt<t_CUpper, t_CLower>::fp_SetUnsigned(CUnsignedInt const &_Value)
	{
		m_Upper = t_CUpper(_Value.m_Upper);
		m_Lower = _Value.m_Lower;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::fp_GetMagnitude() const -> CUnsignedInt
	{
		if (m_Upper < mc_UpperZero)
			return CUnsignedInt(0) - fp_GetUnsigned();
		else
			return fp_GetUnsigned();
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator += (TCInt const &_Value) -> TCInt &
	{
		t_CLower Lower0 = m_Lower;
		t_CLower Lower1 = _Value.m_Lower;
		m_Lower = Lower0 + Lower1;

		fp_AddUpper(_Value.m_Upper);

		constexpr t_CLower c_HalfLower = (t_CLower(1) << (aint)(mc_LowerLastBit));
		constexpr t_CLower c_BelowHalfMask = ((t_CLower(1) << (aint)(mc_LowerLastBit)) - t_CLower(1));
		if (Lower0 >= c_HalfLower)
		{
			if (Lower1 >= c_HalfLower)
				fp_AddUpper(mc_UpperOne);
			else if (((Lower0 & c_BelowHalfMask) + (Lower1 & c_BelowHalfMask)) >= c_HalfLower)
				fp_AddUpper(mc_UpperOne);
		}
		else if (Lower1 >= c_HalfLower)
		{
			if (((Lower0 & c_BelowHalfMask) + (Lower1 & c_BelowHalfMask)) >= c_HalfLower)
				fp_AddUpper(mc_UpperOne);
		}

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator -= (TCInt const &_Value) -> TCInt &
	{
		t_CLower Lower0 = m_Lower;
		t_CLower Lower1 = _Value.m_Lower;
#ifdef DCompiler_MSVC_Workaround
		m_Lower = t_CLower(m_Lower - Lower1) & TCLimitsInt<t_CLower>::mc_AllBits;
#else
		m_Lower -= Lower1;
#endif
		fp_SubtractUpper(_Value.m_Upper);

		if (Lower1 > Lower0)
			fp_SubtractUpper(mc_UpperOne);

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator *= (TCInt const &_Value) -> TCInt &
	{
		if constexpr (mc_bIsSigned)
		{
			CUnsignedInt Result = fp_GetUnsigned();
			Result *= _Value.fp_GetUnsigned();
			fp_SetUnsigned(Result);

			return *this;
		}
		else
		{
			// Narrow unsigned operands promote to int, which can overflow on multiplication.
			using CLowerFactor = TCConditional<(NTraits::cIsFundamental<t_CLower> && sizeof(t_CLower) < sizeof(uint32)), uint32, t_CLower>;
			using CUpperFactor = TCConditional<(NTraits::cIsFundamental<t_CUpper> && sizeof(t_CUpper) < sizeof(uint32)), uint32, t_CUpper>;

			TCInt const Val0 = *this;
			TCInt const Val1 = _Value;
			TCInt Result = CConstants::mc_Zero;

			auto fMultiplyLower = [](t_CLower const &_Left, t_CLower const &_Right)
				{
					return t_CLower(CLowerFactor(_Left) * CLowerFactor(_Right));
				}
			;
			auto fMultiplyUpper = [](auto const &_Left, auto const &_Right)
				{
					return t_CUpper(CUpperFactor(_Left) * CUpperFactor(_Right));
				}
			;

			// Each half-width product fits in the lower part.
			t_CLower And0 = DMibBitRangeOne(0, (mc_LowerBits / 2) - 1, mc_LowerOne);
			t_CLower Lower0 = Val0.m_Lower & And0;
			t_CLower Lower1 = Val1.m_Lower & And0;

			Result += TCInt(mc_UpperZero, fMultiplyLower(Lower0, Lower1));

			t_CLower Lower2 = Val1.m_Lower >> (mc_LowerBits / 2);
			t_CLower Lower3 = Val0.m_Lower >> (mc_LowerBits / 2);

			Result += TCInt(mc_UpperZero, fMultiplyLower(Lower0, Lower2)) << uaint(mc_LowerBits / 2);
			Result += TCInt(mc_UpperZero, fMultiplyLower(Lower1, Lower3)) << uaint(mc_LowerBits / 2);

			Result += TCInt(mc_UpperZero, fMultiplyLower(Lower2, Lower3)) << uaint(mc_LowerBits);

			// These products start at or above bit mc_LowerBits, so only their low mc_UpperBits can contribute.
			Result += TCInt(fMultiplyUpper(Val0.m_Upper, Val1.m_Lower), mc_LowerZero);
			Result += TCInt(fMultiplyUpper(Val1.m_Upper, Val0.m_Lower), mc_LowerZero);

			if constexpr (mc_LowerBits < mc_UpperBits)
				Result += TCInt(fMultiplyUpper(Val0.m_Upper, Val1.m_Upper), 0) << mc_LowerBits;

			*this = Result;

			return *this;
		}
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr bool TCInt<t_CUpper, t_CLower>::fs_IsBitSet(uaint _Bit)
	{
		return false;
	}

	// For unsigned operands and a nonzero divisor, replace this value with the quotient or, if tf_bRemainder is set, the remainder.
	template <typename t_CUpper, typename t_CLower>
	template <bool tf_bRemainder>
	constexpr void TCInt<t_CUpper, t_CLower>::fp_DivideUnsigned(TCInt const &_Divisor)
	{
		constexpr umint c_nDigits = (mc_AllBits + 31) / 32;
		uint32 Dividend[c_nDigits + 1] = {};
		uint32 Divisor[c_nDigits] = {};
		uint32 Quotient[c_nDigits] = {};

		NPrivate::fg_GetDigits(*this, Dividend);
		NPrivate::fg_GetDigits(_Divisor, Divisor);

		NPrivate::fg_DivideDigits<tf_bRemainder>(Dividend, Divisor, Quotient);

		NPrivate::fg_SetDigits(*this, tf_bRemainder ? Dividend : Quotient);
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator /= (TCInt const &_Value) -> TCInt &
	{
		if constexpr (mc_bIsSigned)
		{
			CUnsignedInt Quotient = fp_GetMagnitude();

			Quotient /= _Value.fp_GetMagnitude();

			if ((m_Upper < mc_UpperZero) != (_Value.m_Upper < mc_UpperZero))
				Quotient = CUnsignedInt(0) - Quotient;

			fp_SetUnsigned(Quotient);
		}
		else
			fp_DivideUnsigned<false>(_Value);

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator %= (TCInt const &_Value) -> TCInt &
	{
		if constexpr (mc_bIsSigned)
		{
			CUnsignedInt Remainder = fp_GetMagnitude();

			Remainder %= _Value.fp_GetMagnitude();

			if (m_Upper < mc_UpperZero)
				Remainder = CUnsignedInt(0) - Remainder;

			fp_SetUnsigned(Remainder);
		}
		else
			fp_DivideUnsigned<true>(_Value);

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr inline_small void TCInt<t_CUpper, t_CLower>::fp_SignExtendUpper()
	{
		if constexpr (mc_bIsSigned)
			m_Upper = m_Upper < mc_UpperZero ? t_CUpper(-1) : mc_UpperZero;
		else
			m_Upper = mc_UpperZero;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator >>= (uaint _Value) -> TCInt &
	{
		if (_Value >= uaint(mc_AllBits))
		{
			fp_SignExtendUpper();
			m_Lower = t_CLower(m_Upper);

			return *this;
		}

		aint Value = _Value;
		t_CUpper Upper0 = m_Upper;
		if (Value < aint(mc_LowerBits))
			m_Lower >>= Value;
		else
			m_Lower = mc_LowerZero;

		if (Value < aint(mc_UpperBits))
			m_Upper >>= Value;
		else
			fp_SignExtendUpper();

		if (Value > 0)
		{
			if (aint(mc_LowerBits) >= Value)
				m_Lower |= t_CLower(Upper0 << (aint(mc_LowerBits) - Value));
			else
				m_Lower |= t_CLower(Upper0 >> (Value - aint(mc_LowerBits)));
		}

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator <<= (uaint _Value) -> TCInt &
	{
		if (_Value >= uaint(mc_AllBits))
		{
			m_Upper = mc_UpperZero;
			m_Lower = mc_LowerZero;

			return *this;
		}

		aint Value = _Value;
		t_CLower Lower0 = m_Lower;
		if (Value < aint(mc_LowerBits))
			m_Lower <<= Value;
		else
			m_Lower = mc_LowerZero;

		if (Value < aint(mc_UpperBits))
			m_Upper <<= Value;
		else
			m_Upper = mc_UpperZero;

		if (Value > 0)
		{
			if (Value < aint(mc_LowerBits))
				m_Upper |= t_CUpper(Lower0 >> (aint(mc_LowerBits) - Value));
			else
				m_Upper |= t_CUpper(Lower0) << (Value - aint(mc_LowerBits));
		}

		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator &= (TCInt const &_Value) -> TCInt &
	{
		m_Lower &= _Value.m_Lower;
		m_Upper &= _Value.m_Upper;
		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator ^= (TCInt const &_Value) -> TCInt &
	{
		m_Lower ^= _Value.m_Lower;
		m_Upper ^= _Value.m_Upper;
		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr auto TCInt<t_CUpper, t_CLower>::operator |= (TCInt const &_Value) -> TCInt &
	{
		m_Lower |= _Value.m_Lower;
		m_Upper |= _Value.m_Upper;
		return *this;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr bool TCInt<t_CUpper, t_CLower>::operator == (TCInt const &_Value) const noexcept
	{
		return m_Lower == _Value.m_Lower && m_Upper == _Value.m_Upper;
	}

	template <typename t_CUpper, typename t_CLower>
	constexpr COrdering_Strong TCInt<t_CUpper, t_CLower>::operator <=> (TCInt const &_Value) const noexcept
	{
		if (auto Result = m_Upper <=> _Value.m_Upper; Result != 0)
			return Result;

		return m_Lower <=> _Value.m_Lower;
	}
}

namespace NMib
{
	template <typename tf_CInt>
	constexpr NTraits::TCSmallerType<tf_CInt> fg_GetLower(tf_CInt const &_Integer) noexcept
	{
		return _Integer;
	}

	template <typename tf_CInt>
	constexpr NTraits::TCSmallerType<tf_CInt> fg_GetUpper(tf_CInt const &_Integer) noexcept
	{
		return NTraits::TCSmallerType<tf_CInt>(_Integer >> (sizeof(tf_CInt) * 4));
	}

	template <typename tf_CUpper, typename tf_CLower>
	constexpr typename NNumeric::TCInt<tf_CUpper, tf_CLower>::CLower const &fg_GetLower(NNumeric::TCInt<tf_CUpper, tf_CLower> const &_Integer) noexcept
	{
		return _Integer.m_Lower;
	}

	template <typename tf_CUpper, typename tf_CLower>
	constexpr typename NNumeric::TCInt<tf_CUpper, tf_CLower>::CUpper const &fg_GetUpper(NNumeric::TCInt<tf_CUpper, tf_CLower> const &_Integer) noexcept
	{
		return _Integer.m_Upper;
	}

	template <typename tf_CInteger>
	NTraits::TCUnsigned<tf_CInteger> &fg_Unsigned(tf_CInteger &_Integer)
	{
		return reinterpret_cast<NTraits::TCUnsigned<tf_CInteger> &>(_Integer);
	}

	template <typename tf_CInteger>
	NTraits::TCSigned<tf_CInteger> &fg_Signed(tf_CInteger &_Integer)
	{
		return reinterpret_cast<NTraits::TCSigned<tf_CInteger> &>(_Integer);
	}
}
