// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <Mib/Numeric/fp8>
#include <Mib/Numeric/fp16>
#include <Mib/Numeric/fp32>
#include <Mib/Numeric/fp64>
#include <Mib/Numeric/fp80>
#include <Mib/Numeric/fp128>
#include <Mib/Numeric/fp256>
#include <Mib/Numeric/fp512>
#include <Mib/Numeric/fp1024>
#include <Mib/Numeric/fp2048>
#include <Mib/Numeric/fp4096>
#include <Mib/Numeric/CustomFloat>

#include <cmath>
#include <limits>
#include <float.h>

#include "Test_Malterlib_Numeric_Float.h"

#ifdef DCompiler_MSVC
#	pragma float_control(precise, on)
#	pragma fp_contract(off)
#	pragma fenv_access(on)
#endif

using namespace NMib::NNumeric;
using namespace NMib::NTraits;
namespace
{
	enum EOverloaded : int8
	{
		EOverloaded_MinusThree = -3
		, EOverloaded_Three    = 3
	};

	[[maybe_unused]] int32 operator + (EOverloaded _Value)
	{
		return 7;
	}

	[[maybe_unused]] int32 operator - (EOverloaded _Value)
	{
		return 7;
	}

	enum EDeleted : int8
	{
		EDeleted_MinusThree = -3
	};

	int32 operator + (EDeleted _Value) = delete;
	int32 operator - (EDeleted _Value) = delete;

	struct CPayloadNaN
	{
		ch8 const *m_pName;
		uint32 m_Bits;
	};

	// The fp32 payload 0x42 distinguishes these inputs from a default NaN.
	constexpr CPayloadNaN gc_PayloadNaNs[] =
		{
			{"QuietNaN", 0x7fc00042}
			, {"NegativeQuietNaN", 0xffc00042}
			, {"SignalingNaN", 0x7f800042}
			, {"NegativeSignalingNaN", 0xff800042}
		}
	;

	struct CPayloadNaN64
	{
		ch8 const *m_pName;
		uint64 m_Bits;
	};

	// Restore the fp32 mantissa after conversion so the test input can still be a signaling NaN.
	template <typename tf_CFloat>
	tf_CFloat fg_FromFloat32Bits(uint32 _Bits)
	{
		static_assert(tf_CFloat::mc_MantissaBits >= CIEEEFloat32Emu::mc_MantissaBits, "The test format must hold all 23 mantissa bits of an fp32 NaN");

		CIEEEFloat32Emu Value;
		Value.f_SetAsInteger(_Bits);
		tf_CFloat Result(Value);

		if (Value.f_IsNan())
			Result.f_SetMantissaBits(typename tf_CFloat::CUnsignedInteger(Value.f_GetMantissaBits()) << aint(tf_CFloat::mc_MantissaBits - CIEEEFloat32Emu::mc_MantissaBits));

		return Result;
	}

	struct CFloat_Tests : public NMib::NTest::CTest
	{
		template <typename t_CFloat>
		struct TCConstants
		{
			using CSmallestType = TCSmallestType<t_CFloat, fp64>;

			template <typename tf_CFrom>
			CSmallestType f_Cnv(tf_CFrom const &_From);

			void operator () ();
		};

		template <typename t_CFloat>
		struct TCMultiply
		{
			void operator () ();
		};

		template <typename t_CFloat>
		struct TCDivide
		{
			void operator () ();
		};

		template <typename t_CFloat>
		struct TCRound
		{
			void operator () ();
		};

		template <typename t_CFloat>
		struct TCAddRounding
		{
			void operator () ();
		};

		template <typename t_CFloat>
		struct TCRoundUp
		{
			void operator () ();
		};

		template <typename t_CFloat>
		struct TCInvalid
		{
			void operator () ();
		};

		template <typename t_CFloatLeft>
		struct TCConversion
		{
			template <typename t_CFloatRight>
			struct TCInner
			{
				void operator () ();
			};
		};

		template <typename t_CFloat>
		struct TCConversionTest
		{
			using CSmallestType = TCSmallestType<t_CFloat, fp64>;

			template <typename tf_CFrom>
			CSmallestType f_Cnv(tf_CFrom const &_From);

			void operator () ();
		};

		template <template <typename t_CFloat00> class tf_TCTestTemplate>
		static void fs_TestAll();

		template <typename tf_CType>
		static bool fs_IsNan(tf_CType const &_Type);

		static bool fs_IsNan(bool const &_bType);

		template <typename tf_CType>
		static auto fs_GetName(tf_CType const &_Type);

		static bool fs_GetName(bool const &_bType);

		template <typename tf_CFloat>
		static auto fs_ConvertValue(tf_CFloat const &_Float);

		static auto fs_ConvertValue(bool _bValue);

		template <typename tf_CFloat, typename tf_CFloat2>
		static bool fs_AlmostEqual(tf_CFloat const &_Float, tf_CFloat2 const &_Float2, umint _nBits);

		static bool fs_AlmostEqual(bool _bFloat, bool _bFloat2, umint _nBits);

		template <typename tf_CFloat, typename tf_CEmulateFloat>
		void f_CompareEmulate();

		void f_DoTests();
	};

	template <typename t_CFloat>
	template <typename tf_CFrom>
	auto CFloat_Tests::TCConstants<t_CFloat>::f_Cnv(tf_CFrom const &_From) -> CSmallestType
	{
		return NMib::fg_Convert<CSmallestType>(_From);
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCConstants<t_CFloat>::operator () ()
	{
		DMibTestSuite("Constants")
		{
			DMibExpect(f_Cnv(fg_F0<t_CFloat>()), ==, f_Cnv(0.0));
			DMibExpect(f_Cnv(fg_F0_5<t_CFloat>()), ==, f_Cnv(0.5));
			DMibExpect(f_Cnv(fg_F1<t_CFloat>()), ==, f_Cnv(1.0));
			DMibExpect(f_Cnv(fg_F2<t_CFloat>()), ==, f_Cnv(2.0));
			DMibExpect(f_Cnv(fg_FPi<t_CFloat>()), ==, f_Cnv(3.1415926535897932384626433832795028841971693));
			DMibExpect(f_Cnv(fg_FSqrt2<t_CFloat>()), ==, f_Cnv(1.4142135623730950488016887242096980785696718));
			DMibExpect(f_Cnv(fg_FE<t_CFloat>()), ==, f_Cnv(2.7182818284590452353602874713526624977572470936999));
			// Euler too slow currently
			//DMibExpect(f_Cnv(fg_FEuler<t_CFloat>()), ==, DMibExpr(f_Cnv(0.57721566490153286060651209008240243104215933593992));
			DMibExpect(f_Cnv(fg_FGoldenRatio<t_CFloat>()), ==, f_Cnv(1.61803398874989484820458683436563811772030));
			DMibExpect(f_Cnv(fg_FLog10_2<t_CFloat>()), ==, f_Cnv(0.3010299956639811952137388947244930267681898814));
			DMibExpect(f_Cnv(fg_FLog2_10<t_CFloat>()), ==, f_Cnv(3.3219280948873623478703194294893901758648313930));
			DMibExpect(f_Cnv(fg_FLog10_E<t_CFloat>()), ==, f_Cnv(0.43429448190325182765112891891660508229439700580366));
			DMibExpect(f_Cnv(fg_FLogE_10<t_CFloat>()), ==, f_Cnv(2.3025850929940456840179914546843642076011014886287));
			DMibExpect(f_Cnv(fg_FLog2_E<t_CFloat>()), ==, f_Cnv(1.4426950408889634073599246810018921374266459541529));
			DMibExpect(f_Cnv(fg_FLogE_2<t_CFloat>()), ==, f_Cnv(0.69314718055994530941723212145817656807550013436025));
			DMibExpect(f_Cnv(fg_FInf<t_CFloat>()), ==, f_Cnv(fp64::fs_Inf()));
			DMibExpect(f_Cnv(fg_FNegInf<t_CFloat>()), ==, f_Cnv(fp64::fs_NegInf()));
			DMibExpect(f_Cnv(fg_FQNan<t_CFloat>()), !=, f_Cnv(fp64::fs_QNan()));
			DMibExpect(f_Cnv(fg_FSNan<t_CFloat>()), !=, f_Cnv(fp64::fs_SNan()));
			DMibExpect(f_Cnv(fg_FNegQNan<t_CFloat>()), !=, f_Cnv(fp64::fs_NegQNan()));
			DMibExpect(f_Cnv(fg_FNegSNan<t_CFloat>()), !=, f_Cnv(fp64::fs_NegSNan()));
		};
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCRound<t_CFloat>::operator () ()
	{
		using CInteger = typename t_CFloat::CInteger;
		using CUnsignedInteger = typename t_CFloat::CUnsignedInteger;

		constexpr aint c_MantissaBits = t_CFloat::mc_MantissaBits;
		constexpr aint c_MaxExponent = (aint(1) << (t_CFloat::mc_ExponentBits - 1)) - 1;

		auto fCheck = [&](NMib::NStr::CStr const &_Desc, t_CFloat const &_Value, CInteger const &_Expected)
			{
				DMibTestPath(_Desc);
				DMibExpectTrue(_Value.f_ToIntRound() == _Expected);
				DMibExpectTrue((-_Value).f_ToIntRound() == CInteger(-_Expected));
				DMibExpectTrue(_Value.f_ToUnsignedIntRound() == CUnsignedInteger(_Expected));
			}
		;

		// _Mantissa excludes the implicit leading bit.
		auto fCheckBits = [&](NMib::NStr::CStr const &_Desc, aint _Exponent, CInteger const &_Mantissa, CInteger const &_Expected)
			{
				if (_Exponent > c_MaxExponent || _Exponent >= aint(sizeof(CInteger) * 8 - 1))
					return;

				t_CFloat Value;
				Value.f_SetAllBits(0, t_CFloat::fs_GetExponentBits(CInteger(_Exponent)), _Mantissa);

				fCheck(_Desc, Value, _Expected);
			}
		;

		CInteger const One(1);
		CInteger const MantissaRange = One << c_MantissaBits;

		fCheck("Zero", t_CFloat(fp64(0.0)), CInteger(0));
		fCheck("Quarter", t_CFloat(fp64(0.25)), CInteger(0));
		fCheckBits("LargestBelowHalf", -2, MantissaRange - One, CInteger(0));
		fCheck("Half", t_CFloat(fp64(0.5)), CInteger(1));
		fCheckBits("SmallestAboveHalf", -1, One, CInteger(1));
		fCheckBits("LargestBelowOne", -1, MantissaRange - One, CInteger(1));
		fCheck("One", t_CFloat(fp64(1.0)), CInteger(1));
		fCheckBits("LargestBelowOneAndHalf", 0, (MantissaRange >> 1) - One, CInteger(1));
		fCheck("OneAndHalf", t_CFloat(fp64(1.5)), CInteger(2));
		fCheck("TwoAndHalf", t_CFloat(fp64(2.5)), CInteger(3));
		fCheck("ThreeAndHalf", t_CFloat(fp64(3.5)), CInteger(4));

		if constexpr (c_MaxExponent >= c_MantissaBits) // The rounded value must fit in the float
			fCheckBits("LargestWithHalf", c_MantissaBits - 1, MantissaRange - One, MantissaRange);
		fCheckBits("LargestOddWithFractions", c_MantissaBits - 1, MantissaRange - CInteger(2), MantissaRange - One);
		fCheckBits("SmallestWithoutFractions", c_MantissaBits, CInteger(0), MantissaRange);
		fCheckBits("OddWithoutFractions", c_MantissaBits, One, MantissaRange + One);
		fCheckBits("LargestOdd", c_MantissaBits, MantissaRange - One, MantissaRange + (MantissaRange - One));
		fCheckBits("Large", c_MantissaBits + 2, One, (MantissaRange + One) << 2);

		{
			DMibTestPath("LargestDenormal");
			aint volatile ExponentBits = 0; // Read the exponent at runtime to check how truncation handles large shift counts
			t_CFloat Value;
			Value.f_SetAllBits(0, CInteger(aint(ExponentBits)), MantissaRange - One);

			DMibExpectTrue(Value.f_ToIntRoundTowardZero() == CInteger(0));
			DMibExpectTrue(Value.f_ToUnsignedIntRoundTowardZero() == CUnsignedInteger(0));
		}

		constexpr aint c_LowestExponent = t_CFloat::mc_StorageBits - 1;

		if constexpr (c_LowestExponent <= c_MaxExponent)
		{
			DMibTestPath("Lowest");
			t_CFloat Value;
			Value.f_SetAllBits(1, t_CFloat::fs_GetExponentBits(CInteger(c_LowestExponent)), CInteger(0));

			CInteger const HalfOfLowest = -(One << (c_LowestExponent - 1));
			CInteger const Lowest = HalfOfLowest + HalfOfLowest;

			DMibExpectTrue(Value.f_ToInt() == Lowest);
			DMibExpectTrue(Value.f_ToIntRound() == Lowest);
		}

		if constexpr (c_LowestExponent <= c_MaxExponent)
		{
			DMibTestPath("Unsigned");
			CInteger const ExponentBits = t_CFloat::fs_GetExponentBits(CInteger(c_LowestExponent));
			t_CFloat Smallest;
			Smallest.f_SetAllBits(0, ExponentBits, CInteger(0));
			t_CFloat Largest;
			Largest.f_SetAllBits(0, ExponentBits, MantissaRange - One);

			CUnsignedInteger const UnsignedOne(1);
			CUnsignedInteger const ExpectedSmallest = UnsignedOne << c_LowestExponent;
			CUnsignedInteger const ExpectedLargest = ((UnsignedOne << (c_MantissaBits + 1)) - UnsignedOne) << (c_LowestExponent - c_MantissaBits);

			DMibExpectTrue(Smallest.f_ToUnsignedInt() == ExpectedSmallest);
			DMibExpectTrue(Smallest.f_ToUnsignedIntRound() == ExpectedSmallest);
			DMibExpectTrue(Largest.f_ToUnsignedInt() == ExpectedLargest);
			DMibExpectTrue(Largest.f_ToUnsignedIntRound() == ExpectedLargest);
		}
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCAddRounding<t_CFloat>::operator () ()
	{
		using CInteger = typename t_CFloat::CInteger;

		constexpr aint c_MantissaBits = t_CFloat::mc_MantissaBits;
		constexpr aint c_MinExponent = 2 - (aint(1) << (t_CFloat::mc_ExponentBits - 1));

		// fValue constructs only normal operands. Some of these exponents are too small for fp8.
		if constexpr (c_MinExponent <= -(c_MantissaBits + 3))
		{
			CInteger const LastBit(1);
			CInteger const AllBits = (LastBit << c_MantissaBits) - LastBit;

			auto fValue = [](aint _Exponent, CInteger const &_Mantissa)
				{
					t_CFloat Value;
					Value.f_SetAllBits(0, t_CFloat::fs_GetExponentBits(CInteger(_Exponent)), _Mantissa);

					return Value;
				}
			;

			auto fCheck = [&](NMib::NStr::CStr const &_Desc, t_CFloat const &_Left, t_CFloat const &_Right, t_CFloat const &_Expected)
				{
					DMibTestPath(_Desc);
					DMibExpectTrue(_Left + _Right == _Expected);
					DMibExpectTrue(_Right + _Left == _Expected);
					DMibExpectTrue(-_Left - _Right == -_Expected);
					DMibExpectTrue(-_Right - _Left == -_Expected);
				}
			;

			t_CFloat const One = t_CFloat::fs_One();
			t_CFloat const AboveOne = fValue(0, LastBit);
			t_CFloat const TwoAboveOne = fValue(0, LastBit + LastBit);
			t_CFloat const BelowOne = fValue(-1, AllBits);

			// Adding Half to 1 gives an exact tie.
			t_CFloat const Half = fValue(-(c_MantissaBits + 1), CInteger(0));
			t_CFloat const AboveHalf = fValue(-(c_MantissaBits + 1), LastBit);
			t_CFloat const BelowHalf = fValue(-(c_MantissaBits + 2), AllBits);

			fCheck("One + BelowHalf", One, BelowHalf, One);
			fCheck("One + Half", One, Half, One);
			fCheck("One + AboveHalf", One, AboveHalf, AboveOne);
			fCheck("AboveOne + BelowHalf", AboveOne, BelowHalf, AboveOne);
			fCheck("AboveOne + Half", AboveOne, Half, TwoAboveOne);
			fCheck("AboveOne + AboveHalf", AboveOne, AboveHalf, TwoAboveOne);

			fCheck("AboveOne - BelowHalf", AboveOne, -BelowHalf, AboveOne);
			fCheck("AboveOne - Half", AboveOne, -Half, One);
			fCheck("AboveOne - AboveHalf", AboveOne, -AboveHalf, One);

			// Below 1 the spacing halves, so subtracting Quarter gives a tie.
			t_CFloat const Quarter = fValue(-(c_MantissaBits + 2), CInteger(0));
			t_CFloat const AboveQuarter = fValue(-(c_MantissaBits + 2), LastBit);
			t_CFloat const BelowQuarter = fValue(-(c_MantissaBits + 3), AllBits);
			t_CFloat const ThreeEighths = fValue(-(c_MantissaBits + 2), LastBit << (c_MantissaBits - 1));

			fCheck("One - BelowQuarter", One, -BelowQuarter, One);
			fCheck("One - Quarter", One, -Quarter, One);
			fCheck("One - AboveQuarter", One, -AboveQuarter, BelowOne);
			fCheck("One - ThreeEighths", One, -ThreeEighths, BelowOne);
			fCheck("One - Half", One, -Half, BelowOne);

			DMibExpectTrue(AboveOne - BelowHalf == AboveOne);
			DMibExpectTrue(AboveOne - Half == One);
			DMibExpectTrue(AboveOne - AboveHalf == One);
			DMibExpectTrue(One - BelowQuarter == One);
			DMibExpectTrue(One - Quarter == One);
			DMibExpectTrue(One - AboveQuarter == BelowOne);
			DMibExpectTrue(One - ThreeEighths == BelowOne);
			DMibExpectTrue(One - Half == BelowOne);
		}
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCRoundUp<t_CFloat>::operator () ()
	{
		using CInteger = typename t_CFloat::CInteger;

		CInteger const LastBit(1);
		CInteger const AllBits = (LastBit << t_CFloat::mc_MantissaBits) - LastBit;
		CInteger const LargestExponentBits = (LastBit << t_CFloat::mc_ExponentBits) - CInteger(2);

		auto fValue = [](CInteger const &_ExponentBits, CInteger const &_Mantissa)
			{
				t_CFloat Value;
				Value.f_SetAllBits(0, _ExponentBits, _Mantissa);

				return Value;
			}
		;

		t_CFloat const Half = t_CFloat::fs_Half();
		t_CFloat const One = t_CFloat::fs_One();
		t_CFloat const Two = t_CFloat::fs_Two();

		t_CFloat const LargestDenormal = fValue(CInteger(0), AllBits);
		t_CFloat const Smallest = fValue(CInteger(1), CInteger(0));

		// Halving this value lands exactly halfway between the largest subnormal and the smallest normal.
		t_CFloat const BelowTwiceSmallest = fValue(CInteger(1), AllBits);

		DMibExpectTrue(BelowTwiceSmallest * Half == Smallest);
		DMibExpectTrue(BelowTwiceSmallest / Two == Smallest);
		DMibExpectTrue(-BelowTwiceSmallest / Two == -Smallest);
		DMibExpectTrue(Smallest * fValue(t_CFloat::fs_GetExponentBits(CInteger(-1)), AllBits) == Smallest);
		DMibExpectTrue(fValue(CInteger(1), AllBits - LastBit) / Two == LargestDenormal);

		t_CFloat const Largest = fValue(LargestExponentBits, AllBits);
		t_CFloat const AboveOne = fValue(t_CFloat::fs_GetExponentBits(CInteger(0)), LastBit);

		DMibExpectTrue(Largest * One == Largest);

		DMibExpectTrue(fValue(LargestExponentBits, AllBits - LastBit) * AboveOne == t_CFloat::fs_Inf());
		DMibExpectTrue(-fValue(LargestExponentBits, AllBits - LastBit) * AboveOne == t_CFloat::fs_NegInf());
		DMibExpectTrue(fValue(LargestExponentBits, AllBits - CInteger(2)) * AboveOne == Largest);

		// For spacing u above 1, the significands multiply to (2 - 2 * Steps * u) * (1 + Steps * u) = 2 - 2 * Steps^2 * u^2.
		// Choose Steps so the product exceeds 2 - u but stays below the overflow threshold of 2 - u / 2.
		if constexpr (t_CFloat::mc_MantissaBits >= 6)
		{
			constexpr bool c_bOdd = t_CFloat::mc_MantissaBits % 2 != 0;
			CInteger const Steps = CInteger(c_bOdd ? 3 : 5) << ((t_CFloat::mc_MantissaBits - (c_bOdd ? 5 : 6)) / 2);
			t_CFloat const Left = fValue(LargestExponentBits, AllBits + LastBit - Steps - Steps);
			t_CFloat const Right = fValue(t_CFloat::fs_GetExponentBits(CInteger(0)), Steps);

			DMibExpectTrue(Left * Right == Largest);
			DMibExpectTrue(-Left * Right == -Largest);
		}
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCMultiply<t_CFloat>::operator () ()
	{
		DMibExpect(t_CFloat::fs_Two() * t_CFloat::fs_Two(), ==, t_CFloat(fp64(4.0)));

		umint ExpectedBits = 1;
		if (umint(t_CFloat::mc_MantissaBits) > umint(fp64::mc_MantissaBits))
			ExpectedBits = (t_CFloat::mc_MantissaBits - fp64::mc_MantissaBits) - 1;

		auto fCheckValue = [&](NMib::NStr::CStr const &_Desc, double _Left, double _Right)
			{
				DMibTestPath(_Desc);
				double volatile Left = _Left;
				double volatile Right = _Right;
				t_CFloat Actual = (t_CFloat(fp64(double(Left))) * t_CFloat(fp64(double(Right))));
				t_CFloat Expected = t_CFloat(fp64(double(Left * Right)));
				DMibExpectTrue(Actual.f_AlmostEqual(Expected, ExpectedBits));
			}
		;
		fCheckValue("1/3*1/3", 1.0 / 3.0, 1.0 / 3.0);
		fCheckValue("2/3*2/3", 2.0 / 3.0, 2.0 / 3.0);
		fCheckValue("10*10", 10.0, 10.0);
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCDivide<t_CFloat>::operator () ()
	{
		DMibExpect(t_CFloat::fs_Two() / t_CFloat::fs_Two(), ==, t_CFloat(fp64(1.0)));

		umint ExpectedBits = 1;
		if (umint(t_CFloat::mc_MantissaBits) > umint(fp64::mc_MantissaBits))
			ExpectedBits = (t_CFloat::mc_MantissaBits - fp64::mc_MantissaBits) - 1;

		auto fCheckValue = [&](NMib::NStr::CStr const &_Desc, double _Left, double _Right)
			{
				DMibTestPath(_Desc);
				double volatile Left = _Left;
				double volatile Right = _Right;
				t_CFloat Actual = (t_CFloat(fp64(double(Left))) / t_CFloat(fp64(double(Right))));
				t_CFloat Expected = t_CFloat(fp64(double(Left / Right)));
				DMibExpectTrue(Actual.f_AlmostEqual(Expected, ExpectedBits));
			}
		;

		fCheckValue("1/3", 2.0, 10);
		fCheckValue("1/10", 1.0, 10.0);
		fCheckValue("10/10", 10.0, 10.0);
		fCheckValue("1/0", 1.0, 0.0);
		fCheckValue("1/-0", 1.0, -0.0);
		fCheckValue("-1/0", -1.0, 0.0);
		fCheckValue("-1/-0", -1.0, -0.0);
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCInvalid<t_CFloat>::operator () ()
	{
		DMibTest(DMibExpr(t_CFloat::fs_LimitMax()) * DMibExpr(t_CFloat::fs_Two()) == DMibExpr(t_CFloat::fs_Inf()))(ETestFlag_NoValues);
		DMibTest(DMibExpr(t_CFloat::fs_LimitMin()) * DMibExpr(t_CFloat::fs_Two()) == DMibExpr(t_CFloat::fs_NegInf()))(ETestFlag_NoValues);
	}

	template <typename t_CFloatLeft>
	template <typename t_CFloatRight>
	void CFloat_Tests::TCConversion<t_CFloatLeft>::TCInner<t_CFloatRight>::operator () ()
	{
#define DTestConversion(d_Name, d_Value, d_ExpectBiggerOperator, d_ExpectBigger, d_ExpectSmallerOperator, d_ExpectSmaller) \
	{\
		DMibTestPath("Construct");\
		auto d_Name = d_Value;\
		t_CFloatLeft Converted##d_Name{d_Name}; \
		if constexpr (t_CFloatLeft::mc_MantissaBits >= t_CFloatRight::mc_MantissaBits)\
			DMibExpect(Converted##d_Name, d_ExpectBiggerOperator, d_Name);\
		else\
			DMibExpect(Converted##d_Name, d_ExpectSmallerOperator, d_ExpectSmaller);\
	}\
	{\
		DMibTestPath("Assign");\
		auto d_Name = d_Value;\
		t_CFloatLeft Converted##d_Name;\
		Converted##d_Name = d_Name;\
		if constexpr (t_CFloatLeft::mc_MantissaBits >= t_CFloatRight::mc_MantissaBits)\
			DMibExpect(Converted##d_Name, d_ExpectBiggerOperator, d_Name);\
		else\
			DMibExpect(Converted##d_Name, d_ExpectSmallerOperator, d_ExpectSmaller);\
	}

		DTestConversion(SmallestDenormal, t_CFloatRight::fs_SmallestDenormal(), ==, SmallestDenormal, ==, t_CFloatLeft::fs_Zero());
		DTestConversion(NegSmallestDenormal, t_CFloatRight::fs_NegSmallestDenormal(), ==, NegSmallestDenormal, ==, -t_CFloatLeft::fs_Zero());
		if (t_CFloatLeft::mc_MantissaBits != t_CFloatRight::mc_MantissaBits && umint(t_CFloatLeft::mc_ExponentBits) == umint(t_CFloatRight::mc_ExponentBits))
		{
			DTestConversion(Smallest, t_CFloatRight::fs_Smallest(), ==, Smallest, ==, Smallest);
			DTestConversion(NegSmallest, t_CFloatRight::fs_NegSmallest(), ==, NegSmallest, ==, NegSmallest);
		}
		else
		{
			DTestConversion(Smallest, t_CFloatRight::fs_Smallest(), ==, Smallest, ==, t_CFloatLeft::fs_Zero());
			DTestConversion(NegSmallest, t_CFloatRight::fs_NegSmallest(), ==, NegSmallest, ==, -t_CFloatLeft::fs_Zero());
		}
		DTestConversion(LimitMin, t_CFloatRight::fs_LimitMin(), ==, LimitMin, ==, t_CFloatLeft::fs_NegInf());
		DTestConversion(LimitMax, t_CFloatRight::fs_LimitMax(), ==, LimitMax, ==, t_CFloatLeft::fs_Inf());

		DTestConversion(Float_0, t_CFloatRight::fs_Zero(), ==, Float_0, ==, t_CFloatLeft::fs_Zero());
		DTestConversion(Float_0_5, t_CFloatRight::fs_Half(), ==, Float_0_5, ==, t_CFloatLeft::fs_Half());
		DTestConversion(Float_1, t_CFloatRight::fs_One(), ==, Float_1, ==, t_CFloatLeft::fs_One());
		DTestConversion(Float_2, t_CFloatRight::fs_Two(), ==, Float_2, ==, t_CFloatLeft::fs_Two());
		DTestConversion(Float_E, t_CFloatRight::fs_EulersNumber(), ==, Float_E, ==, t_CFloatLeft::fs_EulersNumber());
		DTestConversion(Float_Pi, t_CFloatRight::fs_Pi(), ==, Float_Pi, ==, t_CFloatLeft::fs_Pi());
		DTestConversion(Float_Sqrt2, t_CFloatRight::fs_Sqrt2(), ==, Float_Sqrt2, ==, t_CFloatLeft::fs_Sqrt2());
		//DTestConversion(Float_Euler, t_CFloatRight::fs_Euler(), ==, Float_Euler, ==, t_CFloatLeft::fs_Euler()); // Slow
		DTestConversion(Float_GoldenRatio, t_CFloatRight::fs_GoldenRatio(), ==, Float_GoldenRatio, ==, t_CFloatLeft::fs_GoldenRatio());
		DTestConversion(Float_Log10_2, t_CFloatRight::fs_Log10_2(), ==, Float_Log10_2, ==, t_CFloatLeft::fs_Log10_2());
		DTestConversion(Float_Log2_10, t_CFloatRight::fs_Log2_10(), ==, Float_Log2_10, ==, t_CFloatLeft::fs_Log2_10());
		DTestConversion(Float_Log10_E, t_CFloatRight::fs_Log10_E(), ==, Float_Log10_E, ==, t_CFloatLeft::fs_Log10_E());
		DTestConversion(Float_LogE_10, t_CFloatRight::fs_LogE_10(), ==, Float_LogE_10, ==, t_CFloatLeft::fs_LogE_10());
		DTestConversion(Float_Log2_E, t_CFloatRight::fs_Log2_E(), ==, Float_Log2_E, ==, t_CFloatLeft::fs_Log2_E());
		DTestConversion(Float_LogE_2, t_CFloatRight::fs_LogE_2(), ==, Float_LogE_2, ==, t_CFloatLeft::fs_LogE_2());
	}

	template <typename t_CFloat>
	template <typename tf_CFrom>
	auto CFloat_Tests::TCConversionTest<t_CFloat>::f_Cnv(tf_CFrom const &_From) -> CSmallestType
	{
		return NMib::fg_Convert<CSmallestType>(_From);
	}

	template <typename t_CFloat>
	void CFloat_Tests::TCConversionTest<t_CFloat>::operator () ()
	{
		fs_TestAll<TCConversion<t_CFloat>::template TCInner>();
	}

	template <template <typename t_CFloat00> class tf_TCTestTemplate>
	void CFloat_Tests::fs_TestAll()
	{
		{
			DMibTestPath("fp8");
			tf_TCTestTemplate<fp8>()();
		}
		{
			DMibTestPath("fp16");
			tf_TCTestTemplate<fp16>()();
		}
		{
			DMibTestPath("fp32");
			tf_TCTestTemplate<fp32>()();
		}
		{
			DMibTestPath("fp32Emu");
			tf_TCTestTemplate<CIEEEFloat32Emu>()();
		}
		{
			DMibTestPath("fp64");
			tf_TCTestTemplate<fp64>()();
		}
		{
			DMibTestPath("fp64Emu");
			tf_TCTestTemplate<CIEEEFloat64Emu>()();
		}
		{
			DMibTestPath("fp80");
			tf_TCTestTemplate<fp80>()();
		}
		{
			DMibTestPath("fp80Emu");
			tf_TCTestTemplate<CIEEEFloat80Emu>()();
		}
		{
			DMibTestPath("fp128");
			tf_TCTestTemplate<fp128>()();
		}
		{
			DMibTestPath("fp256");
			tf_TCTestTemplate<fp256>()();
		}
		/*
		{
			DMibTestPath("fp512");
			tf_TCTestTemplate<fp512>()();
		}
		{
			DMibTestPath("fp1024");
			tf_TCTestTemplate<fp1024>()();
		}
		{
			DMibTestPath("fp2048");
			tf_TCTestTemplate<fp2048>()();
		}
		{
			DMibTestPath("fp4096");
			tf_TCTestTemplate<fp4096>()();
		}*/
	}

	template <typename tf_CType>
	bool CFloat_Tests::fs_IsNan(tf_CType const &_Type)
	{
		return _Type.f_IsNan();
	}

	bool CFloat_Tests::fs_IsNan(bool const &_bType)
	{
		return false;
	}

	template <typename tf_CType>
	auto CFloat_Tests::fs_GetName(tf_CType const &_Type)
	{
		if (_Type.f_IsNan())
			return NMib::NStr::CStr::fs_ToStr(_Type.f_Abs());

		return NMib::NStr::CStr::fs_ToStr(_Type);
	}

	bool CFloat_Tests::fs_GetName(bool const &_bType)
	{
		return NMib::NStr::CStr::fs_ToStr(_bType);
	}

	template <typename tf_CFloat>
	auto CFloat_Tests::fs_ConvertValue(tf_CFloat const &_Float)
	{
		if ((cIsSame<tf_CFloat, fp80> || cIsSame<tf_CFloat, CIEEEFloat80Emu>) && _Float.f_IsQNan())
			return _Float.f_Abs();
		return _Float;
	}

	auto CFloat_Tests::fs_ConvertValue(bool _bValue)
	{
		return _bValue;
	}

	template <typename tf_CFloat, typename tf_CFloat2>
	bool CFloat_Tests::fs_AlmostEqual(tf_CFloat const &_Float, tf_CFloat2 const &_Float2, umint _nBits)
	{
		return _Float.f_AlmostEqual(_Float2, _nBits);
	}

	bool CFloat_Tests::fs_AlmostEqual(bool _bFloat, bool _bFloat2, umint _nBits)
	{
		return _bFloat == _bFloat2;
	}

	template <typename tf_CFloat, typename tf_CEmulateFloat>
	void CFloat_Tests::f_CompareEmulate()
	{
		struct CValue
		{
			ch8 const *m_pDesc;
			tf_CFloat m_Value;
		};

		CValue Values[] =
			{
				{"Max", tf_CFloat::fs_LimitMax()}
				, {"Min", tf_CFloat::fs_LimitMin()}
				, {"SmallestDenormal", tf_CFloat::fs_SmallestDenormal()}
				, {"-SmallestDenormal", tf_CFloat::fs_NegSmallestDenormal()}
				, {"Smallest", tf_CFloat::fs_Smallest()}
				, {"-Smallest", tf_CFloat::fs_NegSmallest()}
				, {"Inf", tf_CFloat::fs_Inf()}
				, {"-Inf", tf_CFloat::fs_NegInf()}
				, {"QNan", tf_CFloat::fs_QNan()}
				, {"-QNan", tf_CFloat::fs_NegQNan()}
				, {"SNan", tf_CFloat::fs_SNan()}
				, {"-SNan", tf_CFloat::fs_NegSNan()}
				, {"Epsilon", tf_CFloat::fs_Epsilon()}
				, {"-Epsilon", -tf_CFloat::fs_Epsilon()}
				, {"(1.0+Epsilon)", tf_CFloat(1.0l) + tf_CFloat::fs_Epsilon()}
				, {"(1.0-Epsilon)", tf_CFloat(1.0l) - tf_CFloat::fs_Epsilon()}
				, {"E", tf_CFloat::fs_EulersNumber()}
				, {"-E", -tf_CFloat::fs_EulersNumber()}
				, {"Pi", tf_CFloat::fs_Pi()}
				, {"-Pi", -tf_CFloat::fs_Pi()}
				, {"2*Pi", tf_CFloat(2.0l) * tf_CFloat::fs_Pi()}
				, {"-2*Pi", tf_CFloat(-2.0l) * tf_CFloat::fs_Pi()}
				, {"Sqrt2", tf_CFloat::fs_Sqrt2()}
				, {"-Sqrt2", -tf_CFloat::fs_Sqrt2()}
				, {"0.0", 0.0l}
				, {"-0.0", -0.0l}
				, {"0.25", 0.25l}
				, {"-0.25", -0.25l}
				, {"0.5", 0.5l}
				, {"-0.5", -0.5l}
				, {"0.75", 0.75l}
				, {"-0.75", -0.75l}
				, {"1.0", 1.0l}
				, {"-1.0", -1.0l}
				, {"1.25", 1.25l}
				, {"-1.25", -1.25l}
				, {"1.5", 1.5l}
				, {"-1.5", -1.5l}
				, {"1.75", 1.75l}
				, {"-1.75", -1.75l}
				, {"2.0", 2.0l}
				, {"-2.0", -2.0l}
				, {"2.25", 2.25l}
				, {"-2.25", -2.25l}
				, {"2.75", 2.75l}
				, {"-2.75", -2.75l}
				, {"3.0", 3.0l}
				, {"-3.0", -3.0l}
				, {"4.0", 4.0l}
				, {"-4.0", -4.0l}
				, {"5.0", 5.0l}
				, {"-5.0", -5.0l}
			}
		;

		auto fCheckBinary = [](NMib::NStr::CStr const &_Desc, tf_CFloat _Value0, tf_CFloat _Value1, auto _fFunctor)
			{
				DMibTestPath(_Desc);
				auto Result = fs_ConvertValue(_fFunctor(tf_CFloat(_Value0), tf_CFloat(_Value1)));
				auto RawResultEmu = _fFunctor(tf_CEmulateFloat(_Value0), tf_CEmulateFloat(_Value1));
				auto ResultEmu = fs_ConvertValue(RawResultEmu);

				bool const bIsExp = _Desc.f_Find(".f_Exp(") >= 0;
				bool const bIsPower = bIsExp || _Desc.f_Find(".f_Pow(") >= 0;

				if constexpr (!cIsSame<decltype(ResultEmu), bool>)
				{
					if (bIsPower && (_Value0.f_IsSNan() || _Value1.f_IsSNan()))
					{
						tf_CFloat const Base = bIsExp ? _Value1 : _Value0;
						tf_CFloat const Power = bIsExp ? _Value0 : _Value1;

						tf_CEmulateFloat Expected(Power.f_IsNan() ? Power : Base);
						Expected.f_SetMantissaBits(Expected.f_GetMantissaBits() | (typename tf_CEmulateFloat::CInteger(1) << (tf_CEmulateFloat::mc_MantissaBits - 1)));

						DMibExpect(RawResultEmu.f_GetAsInteger(), ==, Expected.f_GetAsInteger());

						// Some C libraries return 1 for these identities even with a signaling NaN.
						if (Power == tf_CFloat(0.0l) || Base == tf_CFloat(1.0l))
							DMibExpectTrue(fs_IsNan(Result) || Result == tf_CFloat(1.0l));
						else
							DMibExpectTrue(fs_IsNan(Result));

						return;
					}
				}

				if (bIsPower)
					DMibExpect(fs_IsNan(ResultEmu), ==, fs_IsNan(Result));

				bool bCheckName = true;

				if (cIsSame<tf_CFloat, fp80>)
				{
					if (!fs_IsNan(Result))
						bCheckName = false;
				}
				else if (cIsSame<tf_CFloat, fp64>)
				{
					if (_Desc.f_Find(".f_Pow(") >= 0 || _Desc.f_Find(".f_Exp(") >= 0)
						bCheckName = false;
				}

				if (_Desc.f_Find(".f_Log(") >= 0)
					bCheckName = false;

				if (bCheckName)
					DMibExpect(fs_GetName(ResultEmu), ==, fs_GetName(Result));

				if (!fs_IsNan(Result))
				{
					umint AlmontEqualBits = 0;
					if (_Desc.f_Find(".f_Log(") >= 0)
						AlmontEqualBits = 2;
					else if (cIsSame<tf_CFloat, fp80>)
					{
						if (_Desc.f_Find(".f_Pow(") >= 0 || _Desc.f_Find(".f_Exp(") >= 0)
							AlmontEqualBits = 4;
					}
					else if (cIsSame<tf_CFloat, fp64>)
					{
						if (_Desc.f_Find(".f_Pow(") >= 0 || _Desc.f_Find(".f_Exp(") >= 0)
							AlmontEqualBits = 1;
					}
					else if (cIsSame<tf_CFloat, fp32>)
					{
						if (_Desc.f_Find(".f_Pow(") >= 0 || _Desc.f_Find(".f_Exp(") >= 0)
							AlmontEqualBits = 1;
					}

					if (AlmontEqualBits)
						DMibTest(DMibExpr(fs_AlmostEqual(ResultEmu, Result, AlmontEqualBits)) || DMibExpr(ResultEmu) == DMibExpr(Result));
					else
						DMibExpect(ResultEmu, ==, Result);
				}
			}
		;
		auto fCheckBinaryFunctions = [&](NMib::NStr::CStr const &_LeftDesc, NMib::NStr::CStr const &_RightDesc, tf_CFloat _Value0, tf_CFloat _Value1)
			{
				fCheckBinary
					(
						_LeftDesc + "*" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left * _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "/" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left / _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "+" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left + _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "-" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left - _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "==" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left == _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "<" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left < _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "<=" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left <= _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + ">" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left > _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + ">=" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left >= _Right;
						}
					)
				;
				fCheckBinary
					(
						_LeftDesc + "!=" + _RightDesc
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left != _Right;
						}
					)
				;
				fCheckBinary
					(
						"(" + _LeftDesc + ").f_Pow(" + _RightDesc + ")"
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left.f_Pow(_Right);
						}
					)
				;
				fCheckBinary
					(
						"(" + _LeftDesc + ").f_Exp(" + _RightDesc + ")"
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left.f_Exp(_Right);
						}
					)
				;
				fCheckBinary
					(
						"(" + _LeftDesc + ").f_Log(" + _RightDesc + ")"
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left.f_Log(_Right);
						}
					)
				;
#if 0
				fCheckBinary
					(
						"(" + _LeftDesc + ").f_Mod(" + _RightDesc + ")"
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left.f_Mod(_Right);
						}
					)
				;
				fCheckBinary
					(
						"(" + _LeftDesc + ").f_ArcTan(" + _RightDesc + ")"
						, _Value0
						, _Value1
						, [](auto _Left, auto _Right)
						{
							return _Left.f_ArcTan(_Right);
						}
					)
				;
#endif
			}
		;

		for (auto &Left : Values)
		{
			for (auto &Right : Values)
				fCheckBinaryFunctions(Left.m_pDesc, Right.m_pDesc, Left.m_Value, Right.m_Value);
		}

		auto fCheckUnary = [](NMib::NStr::CStr const &_Desc, tf_CFloat _Value0, auto _fFunctor)
			{
				DMibTestPath(_Desc);
				auto Result = _fFunctor(tf_CFloat(_Value0));
				auto ResultEmu = _fFunctor(tf_CEmulateFloat(_Value0));
				if (fs_IsNan(Result))
					DMibExpect(fs_IsNan(ResultEmu), ==, fs_IsNan(Result));
				else if (!cIsSame<tf_CFloat, fp80>)
					DMibExpect(fs_GetName(ResultEmu), ==, fs_GetName(Result));
				if (!fs_IsNan(Result))
				{
					if
					(
						(
							cIsSame<tf_CFloat, fp80>
#if defined(DArchitecture_arm64) || defined(DArchitecture_arm64e)
							|| true
#endif
						)
						&&
						(
							_Desc.f_Find(".f_LogN()") >= 0
							|| _Desc.f_Find(".f_Log2()") >= 0
							|| _Desc.f_Find(".f_Log10()") >= 0
							|| _Desc.f_Find(".f_ExpN()") >= 0
							|| _Desc.f_Find(".f_Exp2()") >= 0
							|| _Desc.f_Find(".f_Exp10()") >= 0
						)
					)
					{
						umint nBitsEqual = 2;
						DMibExpectTrue(ResultEmu.f_AlmostEqual(Result, nBitsEqual));
					}
					else
						DMibExpect(ResultEmu, ==, Result);
				}
			}
		;
		auto fCheckUnaryFunctions = [&](NMib::NStr::CStr const &_LeftDesc, tf_CFloat _Value0)
			{
#if 0
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Sin()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Sin();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Cos()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Cos();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Tan()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Tan();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_SinH()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_SinH();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_CosH()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_CosH();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_TanH()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_TanH();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_ArcSin()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_ArcSin();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_ArcCos()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_ArcCos();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_ArcTan()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_ArcTan();
						}
					)
				;
#endif
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_ExpN()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_ExpN();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_LogN()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_LogN();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Exp10()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Exp10();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Log10()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Log10();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Exp2()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Exp2();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Log2()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Log2();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Sqrt()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Sqrt();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Sqr()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Sqr();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Floor()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Floor();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Fraction()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Fraction();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Ceil()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Ceil();
						}
					)
				;
				fCheckUnary
					(
						"(" + _LeftDesc + ").f_Abs()"
						, _Value0
						, [](auto _Left)
						{
							return _Left.f_Abs();
						}
					)
				;
			}
		;
		for (auto &Left : Values)
			fCheckUnaryFunctions(Left.m_pDesc, Left.m_Value);
	}

	void CFloat_Tests::f_DoTests()
	{
		DMibTestSuite("Invalid")
		{
			fs_TestAll<TCInvalid>();
		};
#ifdef DMibDebug
		DMibTestSuite("Conversion")
		{
			fs_TestAll<TCConversionTest>();
		};
#endif
		DMibTestCategory("Constants")
		{
			fs_TestAll<TCConstants>();
		};
		DMibTestSuite("Round")
		{
			fs_TestAll<TCRound>();

			// In this format 0.5 is subnormal and 4 is representable only as an integer.
			auto fCheckEmu8 = [](NMib::NStr::CStr const &_Desc, aint _Exponent, aint _Mantissa, aint _Expected)
				{
					DMibTestPath("fp8Emu " + _Desc);
					CIEEEFloat8Emu Value;
					Value.f_SetAllBits(0, _Exponent, _Mantissa);

					DMibExpect(aint(Value.f_ToIntRound()), ==, _Expected);
					DMibExpect(aint((-Value).f_ToIntRound()), ==, -_Expected);
					DMibExpect(aint(Value.f_ToUnsignedIntRound()), ==, _Expected);
				}
			;

			DMibExpectTrue(fp64(CIEEEFloat8Emu::fs_Half()) == fp64(0.5));
			DMibExpectTrue(CIEEEFloat8Emu::fs_Half() + CIEEEFloat8Emu::fs_Half() == CIEEEFloat8Emu::fs_One());

			fCheckEmu8("Zero", 0, 0, 0);
			fCheckEmu8("LargestBelowHalf", 0, 15, 0);
			fCheckEmu8("Half", 0, 16, 1);
			fCheckEmu8("One", 1, 0, 1);
			fCheckEmu8("LargestBelowOneAndHalf", 1, 15, 1);
			fCheckEmu8("OneAndHalf", 1, 16, 2);
			fCheckEmu8("LargestBelowTwoAndHalf", 2, 7, 2);
			fCheckEmu8("TwoAndHalf", 2, 8, 3);
			fCheckEmu8("LargestBelowThreeAndHalf", 2, 23, 3);
			fCheckEmu8("ThreeAndHalf", 2, 24, 4);
			fCheckEmu8("Largest", 2, 31, 4);

			auto fCheckNegative = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _LargestBelowHalf)
				{
					DMibTestPath("Negative " + _Desc);
					using CUnsignedInteger = typename tf_CFloat::CUnsignedInteger;

					DMibExpectTrue((-_LargestBelowHalf).f_ToUnsignedIntRound() == CUnsignedInteger(0));
					DMibExpectTrue((-tf_CFloat::fs_Zero()).f_ToUnsignedIntRound() == CUnsignedInteger(0));
				}
			;

			fCheckNegative("fp32", fp32(0x1.fffffep-2f));
			fCheckNegative("fp32Emu", CIEEEFloat32Emu(fp32(0x1.fffffep-2f)));
			fCheckNegative("fp64", fp64(0x1.fffffffffffffp-2));
			fCheckNegative("fp64Emu", CIEEEFloat64Emu(fp64(0x1.fffffffffffffp-2)));

			// Both truncation and alignment with the rounding addend can require a shift count wider than aint.
			auto fCheckTiny = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Value)
				{
					DMibTestPath("Tiny " + _Desc);
					using CInteger = typename tf_CFloat::CInteger;
					using CUnsignedInteger = typename tf_CFloat::CUnsignedInteger;

					auto fCheckZero = [&](NMib::NStr::CStr const &_Desc, CInteger const &_ExponentBits, CInteger const &_Mantissa)
						{
							DMibTestPath(_Desc);
							_Value.f_SetAllBits(0, _ExponentBits, _Mantissa);

							DMibExpectTrue(_Value.f_ToIntRoundTowardZero() == CInteger(0));
							DMibExpectTrue(_Value.f_ToUnsignedIntRoundTowardZero() == CUnsignedInteger(0));
							DMibExpectTrue(_Value.f_ToIntRound() == CInteger(0));
							DMibExpectTrue((-_Value).f_ToIntRound() == CInteger(0));
							DMibExpectTrue(_Value.f_ToUnsignedIntRound() == CUnsignedInteger(0));
							DMibExpectTrue((-_Value).f_ToUnsignedIntRound() == CUnsignedInteger(0));
						}
					;

					CInteger const One(1);

					fCheckZero("SmallestNormal", One, CInteger(0));
					fCheckZero("SmallestDenormal", CInteger(0), One);

					// The gap from the addend's exponent of -2 is 2^nBits - 1, which narrows to -1 in nBits signed bits.
					for (aint nBits : {32, 64})
					{
						if (nBits < tf_CFloat::mc_ExponentBits - 1)
							fCheckZero("Truncated to " + NMib::NStr::CStr::fs_ToStr(nBits), tf_CFloat::fs_GetExponentBits(-((One << nBits) + One)), CInteger(0));
					}
				}
			;

			fCheckTiny("fp512", fp512());
			fCheckTiny("64 exponent bits", NMib::NNumeric::TCFloat<1, 64, 63, 0>());
			fCheckTiny("96 exponent bits", NMib::NNumeric::TCFloat<1, 96, 31, 0>());

			// The exponent of infinity fits in int64, but computing it via 2^63 would overflow signed arithmetic.
			using CLargeExponent = NMib::NNumeric::TCFloat<0, 63, 1, 0>;

			DMibExpect(CLargeExponent::fs_One().f_ToIntRound(), ==, CLargeExponent::CInteger(1));
			DMibExpect(CLargeExponent::fs_One().f_ToUnsignedIntRound(), ==, CLargeExponent::CUnsignedInteger(1));

			// The native sign bit is padding in this signless format.
			using CPadded = NMib::NNumeric::TCFloat<0, 8, 23, 1, pfp32>;

			DMibExpect(CPadded(1.0f).f_GetAsInteger(), ==, CPadded::CUnsignedInteger(0x3f800000));
			DMibExpect(CPadded(-1.0f).f_GetAsInteger(), ==, CPadded::CUnsignedInteger(0x3f800000));

			using CLargeInteger = NMib::NNumeric::TCFloat<1, 8, 23, 32, pfp32>;

			DMibExpect(CLargeInteger(1.0f).f_GetAsInteger(), ==, CLargeInteger::CUnsignedInteger(0x3f800000));

			auto fHasNativeBits = []<typename tf_CFloat>(tf_CFloat const &_Value, typename tf_CFloat::CUnsignedInteger const &_Bits)
				{
					using CNative = typename tf_CFloat::CImplicitFloat;
					constexpr umint c_nBytes = std::numeric_limits<CNative>::digits == 64 ? 10 : sizeof(CNative);
					static_assert(sizeof(_Bits) < c_nBytes);

					uint8 Expected[c_nBytes] = {};
					memcpy(Expected, &_Bits, sizeof(_Bits));

					return memcmp(&_Value.f_Get(), Expected, c_nBytes) == 0;
				}
			;

			// In these cases, setters preserve other bits within CUnsignedInteger, including TCFloat padding, and zero any native value bytes beyond it.
			auto fCheckSetters = [&]<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Value)
				{
					DMibTestPath("Setters " + _Desc);

					using CUnsignedInteger = typename tf_CFloat::CUnsignedInteger;

					auto fIsChanged = [&](tf_CFloat const &_Float, CUnsignedInteger const &_ChangedBits) -> bool
						{
							if constexpr (sizeof(CUnsignedInteger) < sizeof(typename tf_CFloat::CImplicitFloat))
								return fHasNativeBits(_Float, _Value.f_GetAsInteger() ^ _ChangedBits);
							else
							{
								constexpr umint c_nBytes = sizeof(typename tf_CFloat::CImplicitFloat);
								static_assert(c_nBytes <= 8, "A bytewise comparison of native fp80 would include indeterminate padding");

								uint8 Expected[c_nBytes];
								memcpy(Expected, &_Value.f_Get(), c_nBytes);

								uint8 Changed[c_nBytes];
								memcpy(Changed, &_ChangedBits, c_nBytes);

								for (umint iByte = 0; iByte < c_nBytes; ++iByte)
									Expected[iByte] ^= Changed[iByte];

								return memcmp(&_Float.f_Get(), Expected, c_nBytes) == 0;
							}
						}
					;

					CUnsignedInteger const Change(5);
					CUnsignedInteger const MantissaBits(_Value.f_GetMantissaBits());
					tf_CFloat Mantissa = _Value;
					Mantissa.f_SetMantissaBits(MantissaBits ^ Change);

					DMibExpectTrue(CUnsignedInteger(Mantissa.f_GetMantissaBits()) == (MantissaBits ^ Change));
					DMibExpectTrue(fIsChanged(Mantissa, Change << tf_CFloat::mc_MantissaBitPos));

					Mantissa.f_SetMantissaBits(MantissaBits);

					DMibExpectTrue(fIsChanged(Mantissa, CUnsignedInteger(0)));

					CUnsignedInteger const ExponentBits(_Value.f_GetExponentBits());
					tf_CFloat Exponent = _Value;
					Exponent.f_SetExponentBits(ExponentBits ^ Change);

					DMibExpectTrue(CUnsignedInteger(Exponent.f_GetExponentBits()) == (ExponentBits ^ Change));
					DMibExpectTrue(fIsChanged(Exponent, Change << tf_CFloat::mc_ExponentBitPos));

					Exponent.f_SetExponentBits(ExponentBits);

					DMibExpectTrue(fIsChanged(Exponent, CUnsignedInteger(0)));
				}
			;

			fCheckSetters("Padding", NMib::NNumeric::TCFloat<0, 8, 16, 8, pfp32>(0x1.002468p0f));
			fCheckSetters("Large integer", CLargeInteger(1.0f));
			fCheckSetters("Negative large integer", CLargeInteger(-1.25f));

			auto fCheckSet = [&]<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Value, typename tf_CFloat::CUnsignedInteger _Bits)
				{
					DMibTestPath("Set " + _Desc);
					_Value.f_SetAsInteger(_Bits);
					tf_CFloat const Constructed(_Bits, NMib::EConstexprInitialization_Force);

					DMibExpectTrue(_Value.f_GetAsInteger() == _Bits);
					DMibExpectTrue(fHasNativeBits(_Value, _Bits));
					DMibExpectTrue(fHasNativeBits(Constructed, _Bits));
				}
			;

			using CSmallIntegerFp64 = NMib::NNumeric::TCFloat<1, 8, 23, 0, pfp64>;

			fCheckSet("fp64", CSmallIntegerFp64(-1.0), 0);
			fCheckSet("fp64 bits", CSmallIntegerFp64(1.0), 0x3f800000);

#ifdef DMibPCanDo_fp80
			// These integers cover only part of the ten value bytes. Inspect the bytes without interpreting the result as an fp80.
			using CSmallInteger = NMib::NNumeric::TCFloat<0, 8, 56, 0, pfp80>;
			using CSmallerInteger = NMib::NNumeric::TCFloat<0, 8, 24, 0, pfp80>;

			DMibExpect(CSmallInteger(1.0L).f_GetAsInteger(), ==, CSmallInteger::CUnsignedInteger(0x8000000000000000));
			DMibExpect(CSmallerInteger(1.0L + 0x1p-63L).f_GetAsInteger(), ==, CSmallerInteger::CUnsignedInteger(1));

			fCheckSetters("Small integer", CSmallInteger(1.0L));
			fCheckSetters("Smaller integer", CSmallerInteger(1.0L + 0x1p-63L));
			fCheckSet("fp80", CSmallInteger(-1.0L), 0);
			fCheckSet("fp80 bits", CSmallInteger(1.0L), 0x3f800000);

			using CConst = NMib::NNumeric::TCFloat<1, 15, 63, gc_FloatPaddingBits_fp80, pfp80 const>;

			DMibExpectTrue(CConst(1.0L).f_GetAsInteger() == fp80(1.0L).f_GetAsInteger());
#endif

#if defined(DMibPCanDo_fp80) && !defined(DMibPCanDo_int128)
			// On this target the result has 96 bits and native integer casts stop at 64.
			auto fCheckFp80 = [](NMib::NStr::CStr const &_Desc, pfp80 _Value, fp80::CInteger const &_Expected)
				{
					DMibTestPath("fp80 " + _Desc);
					fp80 Value(_Value);

					DMibExpectTrue(Value.f_ToInt() == _Expected);
					DMibExpectTrue(Value.f_ToIntRound() == _Expected);

					if (_Value >= 0)
					{
						DMibExpectTrue(Value.f_ToUnsignedInt() == fp80::CUnsignedInteger(_Expected));
						DMibExpectTrue(Value.f_ToUnsignedIntRound() == fp80::CUnsignedInteger(_Expected));
					}
				}
			;

			fp80::CInteger const One(1);

			fCheckFp80("2^63 - 1", 0x1p63L - 1, (One << 63) - One);
			fCheckFp80("2^63", 0x1p63L, One << 63);
			fCheckFp80("2^64 - 1", 0x1p64L - 1, (One << 64) - One);
			fCheckFp80("2^64", 0x1p64L, One << 64);
			fCheckFp80("Below 2^95", 0x1p95L - 0x1p31L, ((One << 64) - One) << 31);
			fCheckFp80("-2^63", -0x1p63L, -(One << 63));
			fCheckFp80("Below -2^63", -0x1p63L - 1, -(One << 63) - One);
			fCheckFp80("-2^95", -0x1p95L, -(One << 94) - (One << 94));

			fp80::CUnsignedInteger const UnsignedOne(1);

			DMibExpectTrue(fp80(0x1p95L).f_ToUnsignedInt() == UnsignedOne << 95);
			DMibExpectTrue(fp80(0x1p95L).f_ToUnsignedIntRound() == UnsignedOne << 95);
			DMibExpectTrue(fp80(0x1p96L - 0x1p32L).f_ToUnsignedInt() == ((UnsignedOne << 64) - UnsignedOne) << 32);
#endif
		};
		DMibTestSuite("Exponent Range")
		{
			auto fCheck = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Tiny, aint _nTruncatedBits)
				{
					DMibTestPath(_Desc);
					using CInteger = typename tf_CFloat::CInteger;
					using CUnsignedInteger = typename tf_CFloat::CUnsignedInteger;

					// The exponent gap from 1 is 2^_nTruncatedBits, which becomes zero if narrowed to that width.
					_Tiny.f_SetAllBits(0, tf_CFloat::fs_GetExponentBits(-(CInteger(1) << _nTruncatedBits)), CInteger(0));

					tf_CFloat Smallest;
					Smallest.f_SetAllBits(0, CInteger(1), CInteger(0));

					tf_CFloat SmallestDenormal;
					SmallestDenormal.f_SetAllBits(0, CInteger(0), CInteger(1));

					tf_CFloat Largest;
					Largest.f_SetAllBits(0, (CInteger(1) << tf_CFloat::mc_ExponentBits) - CInteger(2), (CInteger(1) << tf_CFloat::mc_MantissaBits) - CInteger(1));

					tf_CFloat const Zero = tf_CFloat::fs_Zero();
					tf_CFloat const One = tf_CFloat::fs_One();
					tf_CFloat const Two = tf_CFloat::fs_Two();

					auto fCheckValue = [&](NMib::NStr::CStr const &_Desc, tf_CFloat const &_Value)
						{
							DMibTestPath(_Desc);
							DMibExpectTrue(One + _Value == One);
							DMibExpectTrue(_Value + One == One);
							DMibExpectTrue(One - _Value == One);
							DMibExpectTrue(_Value - One == -One);
							DMibExpectTrue(Largest + _Value == Largest);
							DMibExpectTrue(Smallest * _Value == Zero);
							DMibExpectTrue(_Value.f_ToIntRound() == CInteger(0));
							DMibExpectTrue((-_Value).f_ToIntRound() == CInteger(0));
							DMibExpectTrue(_Value.f_ToUnsignedIntRound() == CUnsignedInteger(0));
							DMibExpectTrue(Two.f_Pow(_Value) == One);
						}
					;

					fCheckValue("Tiny", _Tiny);
					fCheckValue("Smallest", Smallest);
					fCheckValue("SmallestDenormal", SmallestDenormal);

					DMibExpectTrue(SmallestDenormal + Largest == Largest);
					DMibExpectTrue(Largest - SmallestDenormal == Largest);
					DMibExpectTrue(SmallestDenormal - Largest == -Largest);
					DMibExpectTrue(Largest + Zero == Largest);
					DMibExpectTrue(Zero - Largest == -Largest);
					DMibExpectTrue(Smallest / Largest == Zero);
				}
			;

			fCheck("fp512", fp512(), 32);
			fCheck("64 exponent bits", NMib::NNumeric::TCFloat<1, 64, 63, 0>(), 32);
			fCheck("96 exponent bits", NMib::NNumeric::TCFloat<1, 96, 31, 0>(), 64);

			{
				DMibTestPath("Conversion");
				using CFrom = NMib::NNumeric::TCFloat<1, 96, 31, 0>;
				using CTo = NMib::NNumeric::TCFloat<1, 64, 63, 0>;

				CFrom::CInteger const One(1);

				// The gap to the smallest normal exponent is 2^64 + 1, which narrows to 1 in both 32 and 64 bits.
				CFrom TooSmall;
				TooSmall.f_SetAllBits(0, CFrom::fs_GetExponentBits(CFrom::CInteger(1) - (One << 63) - (One << 64)), CFrom::CInteger(0));

				DMibExpectTrue(CTo(TooSmall) == CTo::fs_Zero());

				CFrom Tiny;
				Tiny.f_SetAllBits(0, CFrom::fs_GetExponentBits(-(One << 62)), CFrom::CInteger(1));

				CTo Expected;
				Expected.f_SetAllBits(0, CTo::fs_GetExponentBits(-(CTo::CInteger(1) << 62)), CTo::CInteger(1) << 32);

				DMibExpectTrue(CTo(Tiny) == Expected);
			}

			// Near the smallest subnormal, narrowing from fp128 or fp256 can shift out the entire intermediate mantissa.
			auto fCheckDenormal = []<typename tf_CFrom, typename tf_CTo>(NMib::NStr::CStr const &_Desc, tf_CFrom _From, tf_CTo _To)
				{
					DMibTestPath("Denormal " + _Desc);
					using CFromInteger = typename tf_CFrom::CInteger;
					using CToUnsigned = typename tf_CTo::CUnsignedInteger;

					constexpr aint c_HalfExponent = 1 - (aint(1) << (tf_CTo::mc_ExponentBits - 1)) - tf_CTo::mc_MantissaBits;
					CFromInteger const OneAndHalf = CFromInteger(1) << (tf_CFrom::mc_MantissaBits - 1);

					auto fConvert = [&](aint _Exponent, CFromInteger const &_Mantissa)
						{
							_From.f_SetAllBits(0, tf_CFrom::fs_GetExponentBits(CFromInteger(_Exponent)), _Mantissa);

							return tf_CTo(_From).f_GetAsInteger();
						}
					;

					DMibExpectTrue(fConvert(c_HalfExponent - 1, OneAndHalf) == CToUnsigned(0));
					DMibExpectTrue(fConvert(c_HalfExponent, CFromInteger(0)) == CToUnsigned(0));
					DMibExpectTrue(fConvert(c_HalfExponent, CFromInteger(1)) == CToUnsigned(1));
					DMibExpectTrue(fConvert(c_HalfExponent, OneAndHalf) == CToUnsigned(1));
					DMibExpectTrue(fConvert(c_HalfExponent + 1, OneAndHalf) == CToUnsigned(2));
					DMibExpectTrue(fConvert(c_HalfExponent + 2, OneAndHalf >> 1) == CToUnsigned(2));
				}
			;

			fCheckDenormal("fp64 to fp32", fp64(), fp32());
			fCheckDenormal("fp64 to fp32Emu", fp64(), CIEEEFloat32Emu());
			fCheckDenormal("fp128 to fp32", fp128(), fp32());
			fCheckDenormal("fp128 to fp32Emu", fp128(), CIEEEFloat32Emu());
			fCheckDenormal("fp256 to fp32", fp256(), fp32());
			fCheckDenormal("fp256 to fp64", fp256(), fp64());

			// With only one mantissa bit, half the smallest subnormal lies exactly at the exponent cutoff.
			using CSmall = NMib::NNumeric::TCFloat<0, 7, 1, 0>;

			DMibExpect(CSmall(fp64(0x1.8p-64)).f_GetAsInteger(), ==, CSmall::CUnsignedInteger(1));
			DMibExpect(CSmall(fp64(0x1p-64)).f_GetAsInteger(), ==, CSmall::CUnsignedInteger(0));
			DMibExpect(CSmall(fp64(0x1.8p-65)).f_GetAsInteger(), ==, CSmall::CUnsignedInteger(0));

			using CMedium = NMib::NNumeric::TCFloat<0, 15, 1, 0>;
			fp256 BelowSmallest;
			BelowSmallest.f_SetAllBits(0, fp256::fs_GetExponentBits(fp256::CInteger(-16384)), fp256::CInteger(1) << (fp256::mc_MantissaBits - 1));

			DMibExpect(CMedium(BelowSmallest).f_GetAsInteger(), ==, CMedium::CUnsignedInteger(1));

			using CLarge = NMib::NNumeric::TCFloat<0, 63, 1, 0>;

			DMibExpect(CLarge(fp64(1.0)).f_GetAsInteger(), ==, CLarge::fs_One().f_GetAsInteger());
			DMibExpect(CLarge(fp64(1.5)).f_GetAsInteger(), ==, CLarge::fs_One().f_GetAsInteger() + 1);
			DMibExpect(CLarge::fs_MaxExponent().f_GetAsInteger(), ==, CLarge(fp64(0x1p62)).f_GetAsInteger());
			DMibExpect(CLarge(fp64(1.0)).f_Exp2().f_GetAsInteger(), ==, CLarge(fp64(2.0)).f_GetAsInteger());
			DMibExpect(CLarge::fs_Inf().f_Exp2().f_GetAsInteger(), ==, CLarge::fs_Inf().f_GetAsInteger());
			DMibExpect(CLarge::fs_Inf().f_ExpN().f_GetAsInteger(), ==, CLarge::fs_Inf().f_GetAsInteger());
			DMibExpect(CLarge::fs_Inf().f_Exp10().f_GetAsInteger(), ==, CLarge::fs_Inf().f_GetAsInteger());

			for (pfp64 Value : {-0x1p-40, -0x1p-64, -0x1p-65, -0x1p-100})
			{
				DMibTestPath("Negative zero " + NMib::NStr::CStr::fs_ToStr(fp64(Value)));
				DMibExpect(fp8(fp64(Value)).f_GetAsInteger(), ==, (-fp8::fs_Zero()).f_GetAsInteger());
			}

			auto fCheckNan = []<typename tf_CFrom, typename tf_CTo>(NMib::NStr::CStr const &_Desc, tf_CFrom _From, tf_CTo _To)
				{
					DMibTestPath("NaN " + _Desc);
					using CToInteger = typename tf_CTo::CInteger;

					using CFromInteger = typename tf_CFrom::CInteger;
					constexpr bool c_bSameSign = tf_CTo::mc_SignBits == tf_CFrom::mc_SignBits;
					constexpr bool c_bSameFormat = c_bSameSign && tf_CTo::mc_ExponentBits == tf_CFrom::mc_ExponentBits && tf_CTo::mc_MantissaBits == tf_CFrom::mc_MantissaBits;

					tf_CTo const Quiet = tf_CFrom::fs_QNan();
					tf_CTo const NegativeQuiet = tf_CFrom::fs_NegQNan();
					tf_CTo const Signaling = tf_CFrom::fs_SNan();

					DMibExpectTrue(Quiet.f_IsQNan());
					DMibExpectTrue(Quiet.f_GetSignBits() == CToInteger(0));
					DMibExpectTrue(NegativeQuiet.f_IsQNan());
					DMibExpectTrue(NegativeQuiet.f_GetSignBits() == CToInteger(1));
					DMibExpect(Signaling.f_IsSNan(), ==, c_bSameFormat);
					DMibExpect(Signaling.f_IsQNan(), ==, !c_bSameFormat);

					if constexpr (tf_CTo::mc_MantissaBits >= tf_CFrom::mc_MantissaBits)
					{
						CFromInteger const QuietBit = CFromInteger(1) << (tf_CFrom::mc_MantissaBits - 1);
						auto fConvert = [&](CFromInteger const &_Payload)
							{
								_From = tf_CFrom::fs_QNan();
								_From.f_SetMantissaBits(typename tf_CFrom::CUnsignedInteger(_Payload));
								_To = _From;

								return CToInteger(_To.f_GetMantissaBits());
							}
						;
						auto fExpected = [&](CFromInteger const &_Payload)
							{
								return CToInteger(CToInteger(_Payload) << (tf_CTo::mc_MantissaBits - tf_CFrom::mc_MantissaBits));
							}
						;

						DMibExpectTrue(fConvert(QuietBit) == fExpected(QuietBit));
						DMibExpectTrue(fConvert(QuietBit | CFromInteger(1)) == fExpected(QuietBit | CFromInteger(1)));
						DMibExpectTrue(fConvert(CFromInteger(1)) == fExpected(c_bSameFormat ? CFromInteger(1) : CFromInteger(QuietBit | CFromInteger(1))));
					}
				}
			;

			fCheckNan("fp32Emu to fp64Emu", CIEEEFloat32Emu(), CIEEEFloat64Emu());
			fCheckNan("fp32Emu to fp128", CIEEEFloat32Emu(), fp128());
			fCheckNan("fp64Emu to fp256", CIEEEFloat64Emu(), fp256());
			fCheckNan("fp64Emu to fp32Emu", CIEEEFloat64Emu(), CIEEEFloat32Emu());
			fCheckNan("fp32 to fp32Emu", fp32(), CIEEEFloat32Emu());

			// Adding or removing just the sign field counts as a format change.
			using CSignless = NMib::NNumeric::TCFloat<0, 8, 23, 0>;

			DMibExpectTrue(CSignless(CIEEEFloat32Emu::fs_SNan()).f_IsQNan());
			DMibExpectTrue(CIEEEFloat32Emu(CSignless::fs_SNan()).f_IsQNan());

			// Some payloads lose all their set bits when narrowed to fp32. The quiet bit must still distinguish the result from infinity.
			constexpr CPayloadNaN64 c_NaNs[] =
				{
					{"SignalingNaN", 0x7ff0000840000001}
					, {"NegativeSignalingNaN", 0xfff4000000000001}
					, {"SignalingNaN without the highest bits", 0x7ff0000000000001}
					, {"QuietNaN", 0x7ff8000840000001}
					, {"NegativeQuietNaN without other high bits", 0xfff8000000000001}
				}
			;

			for (auto &[pName, Bits] : c_NaNs)
			{
				DMibTestPath(NMib::NStr::CStr("Native fp64 ") + pName);
				fp64 NaN;
				NaN.f_SetAsInteger(Bits);
				CIEEEFloat64Emu EmulatedNaN;
				EmulatedNaN.f_SetAsInteger(Bits);

				pfp64 const volatile Wide = NaN.f_Get();
				fp32 const Narrow(pfp32{static_cast<pfp32>(Wide)});

				DMibExpect(CIEEEFloat32Emu(EmulatedNaN).f_GetAsInteger(), ==, Narrow.f_GetAsInteger());
				DMibExpect(fp32(NaN).f_GetAsInteger(), ==, Narrow.f_GetAsInteger());
			}

			for (auto &[pName, Bits] : gc_PayloadNaNs)
			{
				DMibTestPath(NMib::NStr::CStr("Native fp32 ") + pName);
				pfp32 const volatile Narrow = fg_FromFloat32Bits<fp32>(Bits).f_Get();
				fp64 const Wide(pfp64{static_cast<pfp64>(Narrow)});

				DMibExpect(CIEEEFloat64Emu(fg_FromFloat32Bits<CIEEEFloat32Emu>(Bits)).f_GetAsInteger(), ==, Wide.f_GetAsInteger());
				DMibExpect(fp64(fg_FromFloat32Bits<fp32>(Bits)).f_GetAsInteger(), ==, Wide.f_GetAsInteger());
			}

			CIEEEFloat64Emu QuietNan;
			QuietNan.f_SetAsInteger(0x7ff8000000000000);

			DMibExpect(CIEEEFloat32Emu(QuietNan).f_GetAsInteger(), ==, CIEEEFloat32Emu::CUnsignedInteger(0x7fc00000));

			DMibExpectTrue(CIEEEFloat32Emu(CSmall::fs_QNan()).f_IsQNan());

			// Narrowing discards the only set payload bit. The result must still be a NaN.
			CIEEEFloat32Emu LowNaN;
			LowNaN.f_SetAsInteger(0x7f800001);

			DMibExpectTrue(CSmall(LowNaN).f_IsNan());

			// With few exponent bits, interpreting infinity as a finite exponent can produce a finite power.
			auto fCheckInfinite = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Float)
				{
					DMibTestPath("Infinite " + _Desc);

					auto fCheckResult = [](NMib::NStr::CStr const &_Desc, tf_CFloat const &_Result, fp32 const &_Expected)
						{
							DMibTestPath(_Desc);
							DMibExpect(_Result.f_IsNan(), ==, _Expected.f_IsNan());

							if (!_Expected.f_IsNan())
								DMibExpect(fp32(_Result).f_GetAsInteger(), ==, _Expected.f_GetAsInteger());
						}
					;

					pfp32 const Infinity = std::numeric_limits<pfp32>::infinity();

					for (pfp32 Exponent : {Infinity, -Infinity, std::numeric_limits<pfp32>::quiet_NaN()})
					{
						DMibTestPath(NMib::NStr::CStr::fs_ToStr(fp32(Exponent)));
						tf_CFloat const Value{fp32(Exponent)};

						fCheckResult("Exp2", Value.f_Exp2(), fp32(Exponent).f_Exp2());
						fCheckResult("ExpN", Value.f_ExpN(), fp32(Exponent).f_ExpN());
						fCheckResult("Exp10", Value.f_Exp10(), fp32(Exponent).f_Exp10());

						for (pfp32 Base : {0.0f, -0.0f, 0.5f, -0.5f, 1.0f, -1.0f, 1.25f, -1.25f, 2.0f, Infinity, -Infinity})
							fCheckResult("Pow " + NMib::NStr::CStr::fs_ToStr(fp32(Base)), tf_CFloat(fp32(Base)).f_Pow(Value), fp32(Base).f_Pow(fp32(Exponent)));
					}
				}
			;

			fCheckInfinite("fp8", fp8());
			fCheckInfinite("fp8Emu", CIEEEFloat8Emu());
			fCheckInfinite("2 exponent bits", NMib::NNumeric::TCFloat<1, 2, 13, 0>());
			fCheckInfinite("2 mantissa bits", NMib::NNumeric::TCFloat<1, 5, 2, 0>());
			fCheckInfinite("fp32Emu", CIEEEFloat32Emu());

			auto fCheckExpNaN = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat const &_NaN)
				{
					DMibTestPath(_Desc);
					using CInteger = typename tf_CFloat::CInteger;

					tf_CFloat Expected = _NaN;
					Expected.f_SetMantissaBits(Expected.f_GetMantissaBits() | (CInteger(1) << aint(tf_CFloat::mc_MantissaBits - 1)));

					DMibExpectTrue(_NaN.f_Exp2().f_GetAsInteger() == Expected.f_GetAsInteger());
					DMibExpectTrue(_NaN.f_ExpN().f_GetAsInteger() == Expected.f_GetAsInteger());
					DMibExpectTrue(_NaN.f_Exp10().f_GetAsInteger() == Expected.f_GetAsInteger());
				}
			;

			for (auto &[pName, Bits] : gc_PayloadNaNs)
			{
				DMibTestPath(NMib::NStr::CStr("Exp ") + pName);

				fCheckExpNaN("fp32", fg_FromFloat32Bits<fp32>(Bits));
				fCheckExpNaN("fp32Emu", fg_FromFloat32Bits<CIEEEFloat32Emu>(Bits));
				fCheckExpNaN("fp64Emu", fg_FromFloat32Bits<CIEEEFloat64Emu>(Bits));
				fCheckExpNaN("fp128", fg_FromFloat32Bits<fp128>(Bits));
			}

			for (auto &[pName, Bits] : gc_PayloadNaNs)
			{
				DMibTestPath(NMib::NStr::CStr("Pow ") + pName);

				fp32 NaN;
				NaN.f_SetAsInteger(Bits);
				CIEEEFloat32Emu EmulatedNaN;
				EmulatedNaN.f_SetAsInteger(Bits);

				for (pfp32 Other : {std::numeric_limits<pfp32>::infinity(), -std::numeric_limits<pfp32>::infinity(), 2.0f})
				{
					DMibTestPath(NMib::NStr::CStr::fs_ToStr(fp32(Other)));
					CIEEEFloat32Emu const EmulatedOther{fp32(Other)};

					DMibExpect(EmulatedNaN.f_Pow(EmulatedOther).f_GetAsInteger(), ==, Bits | 0x400000);
					DMibExpect(EmulatedOther.f_Pow(EmulatedNaN).f_GetAsInteger(), ==, Bits | 0x400000);
					DMibExpect(NaN.f_Pow(fp32(Other)).f_GetAsInteger(), ==, Bits | 0x400000);
					DMibExpect(fp32(Other).f_Pow(NaN).f_GetAsInteger(), ==, Bits | 0x400000);
				}

				// Native pow implementations differ on signaling NaNs in these cases.
				CIEEEFloat32Emu const EmulatedOne = CIEEEFloat32Emu::fs_One();

				DMibExpect(EmulatedNaN.f_Pow(EmulatedOne).f_GetAsInteger(), ==, Bits | 0x400000);

				uint32 const Identity = EmulatedNaN.f_IsQNan() ? EmulatedOne.f_GetAsInteger() : Bits | 0x400000;

				DMibExpect(EmulatedNaN.f_Pow(CIEEEFloat32Emu::fs_Zero()).f_GetAsInteger(), ==, Identity);
				DMibExpect(EmulatedNaN.f_Pow(-CIEEEFloat32Emu::fs_Zero()).f_GetAsInteger(), ==, Identity);
				DMibExpect(EmulatedOne.f_Pow(EmulatedNaN).f_GetAsInteger(), ==, Identity);

				// When both operands are NaNs, the exponent supplies the result.
				CIEEEFloat32Emu PowerNaN;
				PowerNaN.f_SetAsInteger(0xffc00012);

				DMibExpect(EmulatedNaN.f_Pow(PowerNaN).f_GetAsInteger(), ==, 0xffc00012);
				DMibExpect(PowerNaN.f_Pow(EmulatedNaN).f_GetAsInteger(), ==, Bits | 0x400000);
			}

			auto fCheckNative = [](NMib::NStr::CStr const &_Desc, pfp64 _Value)
				{
					DMibTestPath("Native " + _Desc);
					pfp64 volatile Value = _Value;
					pfp32 const Expected = pfp32(Value);

					DMibExpect(fp32(fp64(_Value)), ==, fp32(Expected));
					DMibExpect(fp32(fp128(fp64(_Value))), ==, fp32(Expected));
				}
			;

			fCheckNative("1.5 * 2^-151", 0x1.8p-151);
			fCheckNative("2^-150", 0x1p-150);
			fCheckNative("Above 2^-150", 0x1.0000000000001p-150);
			fCheckNative("1.5 * 2^-150", 0x1.8p-150);
			fCheckNative("1.5 * 2^-149", 0x1.8p-149);
			fCheckNative("1.25 * 2^-148", 0x1.4p-148);
			fCheckNative("Above a tie", 0x1.0000010000001p0);

			DMibExpectTrue(fp32(fp128(fp64(1.0)) + fp128(fp64(0x1p-24)) + fp128(fp64(0x1p-112))) == fp32(0x1.000002p0f));

			{
				DMibTestPath("Internal integer");
				using CInternal = CIEEEFloat32Emu::CInternalFloat;
				using CInternalInteger = CInternal::CSignedMantissa;

				auto fCheckInteger = [](NMib::NStr::CStr const &_Desc, fp64 _Value, CInternalInteger _Expected, bool _bExpectedOverflow)
					{
						DMibTestPath(_Desc);
						bool bOverflow = false;
						CInternalInteger const Result = CInternal(CIEEEFloat32Emu(_Value)).f_ToInt(bOverflow);

						DMibExpect(Result, ==, _Expected);
						DMibExpect(bOverflow, ==, _bExpectedOverflow);
					}
				;

				using CLimits = NMib::TCLimitsInt<CInternalInteger>;

				fCheckInteger("-2^63", fp64(-0x1p63), CLimits::mc_Min, false);
				fCheckInteger("Below -2^63", fp64(-0x1.000002p63), CLimits::mc_Max, true);
				fCheckInteger("2^63", fp64(0x1p63), CLimits::mc_Max, true);
				fCheckInteger("Above -2^63", fp64(-0x1.fffffep62), CInternalInteger(-0x1.fffffep62), false);

				bool bReused = false;

				CInternal(CIEEEFloat32Emu(fp64(0x1p63))).f_ToInt(bReused);

				DMibExpectTrue(bReused);

				CInternal(CIEEEFloat32Emu(fp64(1.0))).f_ToInt(bReused);

				DMibExpectFalse(bReused);

				CInternal Lowest = CInternal::fs_FromInt(CLimits::mc_Min);

				DMibExpect(fp64(Lowest.f_GetFloat()), ==, fp64(-0x1p63));
				DMibExpect(Lowest.f_ToInt(bReused), ==, CLimits::mc_Min);

				CInternal const Largest = CInternal::fs_FromInt(CLimits::mc_Max);
				CInternal Sum = Largest;
				Sum.f_Add(Largest);
				CInternal NegativeSum = Lowest;
				NegativeSum.f_Add(Lowest);
				CInternal Difference = Largest;
				Difference.f_Sub(Largest);

				DMibExpect(fp64(Sum.f_GetFloat()), ==, fp64(0x1p64));
				DMibExpect(fp64(NegativeSum.f_GetFloat()), ==, fp64(-0x1p64));
				DMibExpect(fp64(Difference.f_GetFloat()), ==, fp64(0.0));

				CInternal SumRemainder = Sum;
				SumRemainder.f_Remainder();

				DMibExpect(fp64(SumRemainder.f_GetFloat()), ==, fp64(0.0));

				// The exact sum is odd and needs one more bit than the internal precision allows.
				CInternal OddSum = Largest;
				OddSum.f_Add(CInternal::fs_FromInt(CLimits::mc_Max - 3));
				CInternal TwiceOddSum = OddSum;
				TwiceOddSum.f_Add(OddSum);
				CInternal OddSumRemainder = OddSum;
				OddSumRemainder.f_Remainder();

				// Subtract 2^63 to expose the discarded bit. Rounding to nearest even would give mc_Max - 3.
				CInternal OddSumLess = OddSum;
				OddSumLess.f_Add(Lowest);

				bool bOddSumOverflow = false;

				DMibExpect(OddSumLess.f_ToInt(bOddSumOverflow), ==, CLimits::mc_Max - 5);
				DMibExpectFalse(bOddSumOverflow);
				DMibExpect(fp64(OddSum.f_GetFloat()), ==, fp64(0x1p64));
				DMibExpect(fp64(TwiceOddSum.f_GetFloat()), ==, fp64(0x1p65));
				DMibExpect(fp64(OddSumRemainder.f_GetFloat()), ==, fp64(0.0));

				CInternal Remainder = CInternal(CIEEEFloat32Emu(fp64(5.75)));
				Remainder.f_Remainder();

				DMibExpect(fp64(Remainder.f_GetFloat()), ==, fp64(0.75));

				CInternal const Tiny = CIEEEFloat32Emu(fp64(0x1p-100));
				CInternal ZeroPlusTiny = Difference;
				ZeroPlusTiny.f_Add(Tiny);
				CInternal TinyPlusZero = Tiny;
				TinyPlusZero.f_Add(Difference);

				DMibExpect(fp64(ZeroPlusTiny.f_GetFloat()), ==, fp64(0x1p-100));
				DMibExpect(fp64(TinyPlusZero.f_GetFloat()), ==, fp64(0x1p-100));

				CInternal const Zero = CIEEEFloat32Emu::fs_Zero();
				CInternal const One = CIEEEFloat32Emu::fs_One();
				CInternal const Large = CIEEEFloat32Emu(fp64(0x1p100));

				CInternal ZeroProduct = Zero;
				ZeroProduct.f_Mul(Large);
				ZeroProduct.f_Mul(Large);

				bool bZeroOverflow = false;

				DMibExpect(ZeroProduct.f_ToInt(bZeroOverflow), ==, CInternalInteger(0));
				DMibExpectFalse(bZeroOverflow);

				CInternal::CExponent const LowestExponent = CInternal::CExponent(1) - (CInternal::CExponent(1) << (CInternal::mc_InternalExponentBits - 1));

				DMibExpect(Zero.m_Exponent, ==, LowestExponent);
				DMibExpect(ZeroProduct.m_Exponent, ==, LowestExponent);

				CInternal OneRemainder = One;
				OneRemainder.f_Remainder();

				CInternal NegativeRemainder = CIEEEFloat32Emu(fp64(-1.0));
				NegativeRemainder.f_Remainder();

				CInternal const NegativeZero = -CIEEEFloat32Emu::fs_Zero();
				CInternal ZeroSum = NegativeZero;
				ZeroSum.f_Add(Zero);

				CInternal NegativeZeroSum = NegativeZero;
				NegativeZeroSum.f_Add(NegativeZero);

				CInternal NegativeZeroDifference = NegativeZero;
				NegativeZeroDifference.f_Sub(Zero);

				DMibExpectTrue(OneRemainder.f_AlmostEqual(Zero, 0));
				DMibExpectTrue(ZeroProduct.f_AlmostEqual(Zero, 0));
				DMibExpectTrue(NegativeRemainder.f_AlmostEqual(Zero, 0));
				DMibExpect(NegativeRemainder.f_GetFloat().f_GetAsInteger(), ==, (-CIEEEFloat32Emu::fs_Zero()).f_GetAsInteger());
				DMibExpectTrue(ZeroSum.f_AlmostEqual(NegativeZero, 0));
				DMibExpect(ZeroSum.f_GetFloat().f_GetAsInteger(), ==, CIEEEFloat32Emu::fs_Zero().f_GetAsInteger());
				DMibExpect(NegativeZeroSum.f_GetFloat().f_GetAsInteger(), ==, (-CIEEEFloat32Emu::fs_Zero()).f_GetAsInteger());
				DMibExpect(NegativeZeroDifference.f_GetFloat().f_GetAsInteger(), ==, (-CIEEEFloat32Emu::fs_Zero()).f_GetAsInteger());
				DMibExpectTrue(Difference.f_AlmostEqual(Zero, 0));
				DMibExpectTrue(CInternal::fs_FromInt(0).f_AlmostEqual(Zero, 0));

				CInternal Two = CInternal::fs_FromInt(2);
				CInternal const Three = CInternal::fs_FromInt(3);
				int volatile AllBits = sizeof(CInternalInteger) * 8; // Exercise the full-width shift boundary at runtime

				DMibExpectFalse(Two.f_AlmostEqual(Three, -1));
				DMibExpectFalse(Two.f_AlmostEqual(Three, 0));
				DMibExpectTrue(Two.f_AlmostEqual(Three, 1));
				DMibExpectTrue(Two.f_AlmostEqual(Three, AllBits - 1));
				DMibExpectTrue(Two.f_AlmostEqual(Three, AllBits));
				DMibExpectTrue(Two.f_AlmostEqual(Three, AllBits + 1));

				CInternal Infinite = Largest;
				Infinite.f_Exp2();

				CInternal InfiniteSum = Infinite;
				InfiniteSum.f_Add(CIEEEFloat32Emu::fs_Half());

				CInternal InfiniteProduct = InfiniteSum;
				InfiniteProduct.f_Mul(InfiniteSum);

				DMibExpectTrue(Infinite.f_GetFloat() == CIEEEFloat32Emu::fs_Inf());
				DMibExpectTrue(InfiniteSum.f_GetFloat() == CIEEEFloat32Emu::fs_Inf());
				DMibExpectTrue(InfiniteProduct.f_GetFloat() == CIEEEFloat32Emu::fs_Inf());
			}

			{
				DMibTestPath("Internal exponent");
				// The exponent of 2^(±2^40) cannot fit in the int32 used for fp32 exponents.
				CIEEEFloat32Emu Power(fp64(double(int64(1) << 40)));

				DMibExpectTrue(CIEEEFloat32Emu::fs_Two().f_Pow(Power) == CIEEEFloat32Emu::fs_Inf());
				DMibExpectTrue(CIEEEFloat32Emu::fs_Two().f_Pow(-Power) == CIEEEFloat32Emu::fs_Zero());
				DMibExpectTrue((-Power).f_Exp2() == CIEEEFloat32Emu::fs_Zero());
			}
		};
		DMibTestSuite("Add Rounding")
		{
			fs_TestAll<TCAddRounding>();
		};
		DMibTestSuite("Add With Several Sign Bits")
		{
			using CTwoSignBits = NMib::NNumeric::TCFloat<2, 5, 9, 0>;
			CTwoSignBits const One = CTwoSignBits::fs_One();
			CTwoSignBits const Two = CTwoSignBits::fs_Two();
			CTwoSignBits const Infinity = CTwoSignBits::fs_Inf();

			auto fNegative = [](CTwoSignBits _Value)
				{
					_Value.f_SetSignBits(1);

					return _Value;
				}
			;

			DMibExpect((One + One).f_GetAsInteger(), ==, Two.f_GetAsInteger());
			DMibExpect((fNegative(One) + fNegative(One)).f_GetAsInteger(), ==, fNegative(Two).f_GetAsInteger());
			DMibExpect((One - Two).f_GetAsInteger(), ==, fNegative(One).f_GetAsInteger());
			DMibExpect((One + fNegative(One)).f_GetAsInteger(), ==, CTwoSignBits::fs_Zero().f_GetAsInteger());
			DMibExpect((Infinity + Infinity).f_GetAsInteger(), ==, Infinity.f_GetAsInteger());
			DMibExpect((fNegative(Infinity) + fNegative(Infinity)).f_GetAsInteger(), ==, fNegative(Infinity).f_GetAsInteger());
		};
		DMibTestSuite("Subtract Signless")
		{
			auto fCheck = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Value)
				{
					DMibTestPath(_Desc);
					tf_CFloat const Zero = tf_CFloat::fs_Zero();
					tf_CFloat const One = tf_CFloat::fs_One();
					tf_CFloat const Two = tf_CFloat::fs_Two();
					tf_CFloat const Tiny = tf_CFloat::fs_Smallest();

					DMibExpectTrue(Two - One == One);
					DMibExpectTrue(One - One == Zero);
					DMibExpectTrue(One - Two == One);
					DMibExpectTrue(One - Zero == One);
					DMibExpectTrue(Zero - One == One);
					DMibExpectTrue(One - Tiny == One);
					DMibExpectTrue((tf_CFloat::fs_Inf() - tf_CFloat::fs_Inf()).f_IsNan());
					DMibExpectTrue((One - tf_CFloat::fs_QNan()).f_IsNan());

					_Value = Two;
					_Value -= _Value;

					DMibExpectTrue(_Value == Zero);
				}
			;

			fCheck("32 bits", NMib::NNumeric::TCFloat<0, 8, 24, 0>());
			fCheck("64 bits", NMib::NNumeric::TCFloat<0, 11, 53, 0>());
		};
		DMibTestSuite("Round Up")
		{
			fs_TestAll<TCRoundUp>();

			auto fCheckConversion = []<typename tf_CFrom, typename tf_CTo>(NMib::NStr::CStr const &_Desc, tf_CFrom _From, tf_CTo _Smallest)
				{
					DMibTestPath("Conversion " + _Desc);
					using CFromInteger = typename tf_CFrom::CInteger;
					using CToInteger = typename tf_CTo::CInteger;

					constexpr aint c_MaxExponent = (aint(1) << (tf_CTo::mc_ExponentBits - 1)) - 1;
					CFromInteger const AllBits = (CFromInteger(1) << tf_CFrom::mc_MantissaBits) - CFromInteger(1);

					_Smallest.f_SetAllBits(0, CToInteger(1), CToInteger(0));

					_From.f_SetAllBits(0, tf_CFrom::fs_GetExponentBits(CFromInteger(-c_MaxExponent)), AllBits);

					DMibExpectTrue(tf_CTo(_From) == _Smallest);
					DMibExpectTrue(tf_CTo(-_From) == -_Smallest);

					_From.f_SetAllBits(0, tf_CFrom::fs_GetExponentBits(CFromInteger(0)), AllBits);

					DMibExpectTrue(tf_CTo(_From) == tf_CTo::fs_Two());

					_From.f_SetAllBits(0, tf_CFrom::fs_GetExponentBits(CFromInteger(c_MaxExponent)), AllBits);

					DMibExpectTrue(tf_CTo(_From) == tf_CTo::fs_Inf());
				}
			;

			fCheckConversion("fp64 to fp32", fp64(), fp32());
			fCheckConversion("fp64 to fp32Emu", fp64(), CIEEEFloat32Emu());
			fCheckConversion("fp64 to fp16", fp64(), fp16());
			fCheckConversion("fp128 to fp64", fp128(), fp64());
			fCheckConversion("fp128 to fp64Emu", fp128(), CIEEEFloat64Emu());
		};
		DMibTestSuite("Multiply")
		{
			fs_TestAll<TCMultiply>();
		};
		DMibTestSuite("Divide")
		{
			fs_TestAll<TCDivide>();
		};
		DMibTestSuite("Divide Rounding")
		{
			// Each exact quotient has magnitude just below the midpoint between adjacent representable magnitudes.
			auto fCheck = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Dividend, uint64 _DividendBits, uint64 _DivisorBits, uint64 _ExpectedBits)
				{
					DMibTestPath(_Desc);
					using CUnsignedInteger = typename tf_CFloat::CUnsignedInteger;

					_Dividend.f_SetAsInteger(CUnsignedInteger(_DividendBits));

					tf_CFloat Divisor;
					Divisor.f_SetAsInteger(CUnsignedInteger(_DivisorBits));

					DMibExpect(uint64((_Dividend / Divisor).f_GetAsInteger()), ==, _ExpectedBits);
				}
			;

			auto fCheckFp32 = [&](NMib::NStr::CStr const &_Desc, uint32 _DividendBits, uint32 _DivisorBits, uint32 _ExpectedBits)
				{
					fCheck("fp32 " + _Desc, fp32(), _DividendBits, _DivisorBits, _ExpectedBits);
					fCheck("fp32Emu " + _Desc, CIEEEFloat32Emu(), _DividendBits, _DivisorBits, _ExpectedBits);
				}
			;

			fCheckFp32("Normal", 0x07900010, 0x00400002, 0x4710000b);
			fCheckFp32("Denormal", 0x2fffff6f, 0xf0ffffff, 0x8007fffb);
			fCheckFp32("LargeDenormal", 0x08fffffd, 0x487fffff, 0x003fffff);

			auto fCheckFp64 = [&](NMib::NStr::CStr const &_Desc, uint64 _DividendBits, uint64 _DivisorBits, uint64 _ExpectedBits)
				{
					fCheck("fp64 " + _Desc, fp64(), _DividendBits, _DivisorBits, _ExpectedBits);
					fCheck("fp64Emu " + _Desc, CIEEEFloat64Emu(), _DividendBits, _DivisorBits, _ExpectedBits);
				}
			;

			fCheckFp64("Small", 0x77b9000000000800, 0x7fe0000000000008, 0x37c90000000007f3);
			fCheckFp64("Large", 0x625ffdffffffffff, 0x2550000002001000, 0x7cfffdfffc002001);
			fCheckFp64("Negative", 0x1bdbffffdf7fffff, 0x8000000200000040, 0xdcebffffdc000003);
		};
		DMibTestSuite("From Integer")
		{
			auto fCheckFloat = []<typename tf_CFloat, typename tf_CNative, typename tf_CInteger>(NMib::NStr::CStr const &_Desc, tf_CFloat _Float, tf_CNative _Native, tf_CInteger _Value)
				{
					DMibTestPath(_Desc);
					tf_CInteger volatile Value = _Value;
					_Native = tf_CNative(Value);

					DMibExpect(fp64(tf_CFloat::fs_FromInt(_Value)), ==, fp64(double(_Native)));
				}
			;

			auto fCheck = [&](NMib::NStr::CStr const &_Desc, auto _Value)
				{
					DMibTestPath(_Desc);
					fCheckFloat("fp32", fp32(), pfp32(), _Value);
					fCheckFloat("fp32Emu", CIEEEFloat32Emu(), pfp32(), _Value);
					fCheckFloat("fp64", fp64(), pfp64(), _Value);
					fCheckFloat("fp64Emu", CIEEEFloat64Emu(), pfp64(), _Value);
				}
			;

			auto fCheckAround = [&](NMib::NStr::CStr const &_Desc, int64 _Value)
				{
					DMibTestPath(_Desc);
					for (int64 Offset = -3; Offset <= 3; ++Offset)
					{
						DMibTestPath(NMib::NStr::CStr::fs_ToStr(Offset));
						fCheck("Positive", _Value + Offset);
						fCheck("Negative", -(_Value + Offset));
						fCheck("Unsigned", uint64(_Value + Offset));
					}
				}
			;

			for (aint nBits : {22, 23, 24, 25, 31, 51, 52, 53, 54, 62})
				fCheckAround(NMib::NStr::CStr(NMib::NStr::CStr::CFormat("2^{}") << nBits), int64(1) << nBits);

			fCheck("Wide", int64(-20905025742261002));
			fCheck("TieToEven", (int64(1) << 54) + 6);
			fCheck("AboveTie", (int64(1) << 60) + (int64(1) << 7) + 1);
			fCheck("Lowest int8", int8(-128));
			fCheck("Lowest wchar_t", std::numeric_limits<wchar_t>::min());
			fCheck("Lowest int32", NMib::TCLimitsInt<int32>::mc_Min);
			fCheck("Lowest int64", NMib::TCLimitsInt<int64>::mc_Min);
			fCheck("Largest int32", NMib::TCLimitsInt<int32>::mc_Max);
			fCheck("Largest int64", NMib::TCLimitsInt<int64>::mc_Max);
			fCheck("Largest uint32", NMib::TCLimitsInt<uint32>::mc_Max);
			fCheck("Largest uint64", NMib::TCLimitsInt<uint64>::mc_Max);

			int64 volatile Volatile = -1;

			DMibExpectTrue(fp64::fs_FromInt(Volatile) == fp64(-1.0));
#ifdef __SIZEOF_INT128__
			__int128 volatile VolatileWide = 1;
			unsigned __int128 volatile VolatileUnsignedWide = (unsigned __int128)(1) << 90;

			DMibExpectTrue(fp256::fs_FromInt(VolatileWide) == fp256(fp64(1.0)));
			DMibExpectTrue(fp256::fs_FromInt(VolatileUnsignedWide) == fp256(fp64(0x1p90)));
#endif

			enum ESmall
			{
				ESmall_Three = 3
			};

			DMibExpectTrue(fp8::fs_FromInt(ESmall_Three) == fp8(fp64(3.0)));
			DMibExpectTrue(fp64::fs_FromInt(ESmall_Three) == fp64(3.0));

			enum ENegative : int8
			{
				ENegative_MinusOne = -1
				, ENegative_Lowest = -128
			};

			DMibExpectTrue(fp64::fs_FromInt(ENegative_Lowest) == fp64(-128.0));
			DMibExpectTrue(fp128::fs_FromInt(ENegative_MinusOne) == fp128(fp64(-1.0)));
			DMibExpectTrue(fp256::fs_FromInt(ENegative_MinusOne) == fp256(fp64(-1.0)));
			DMibExpectTrue(fp256::fs_FromInt(ENegative_Lowest) == fp256(fp64(-128.0)));

			enum class EScoped : int8
			{
				mc_MinusThree = -3
			};

			DMibExpectTrue(fp64::fs_FromInt(EScoped::mc_MinusThree) == fp64(-3.0));

#ifdef __SIZEOF_INT128__
			enum class EWide : unsigned __int128
			{
				mc_High = (unsigned __int128)(1) << 90
			};

			enum class ESignedWide : __int128
			{
				mc_Lowest = -((__int128)(1) << 126) * 2
			};

			DMibExpectTrue(fp64::fs_FromInt(EWide::mc_High) == fp64(0x1p90));
			DMibExpectTrue(fp64::fs_FromInt(ESignedWide::mc_Lowest) == fp64(-0x1p127));
			DMibExpectTrue(fp256::fs_FromInt((unsigned __int128)(1) << 90) == fp256(fp64(0x1p90)));
			DMibExpectTrue(fp256::fs_FromInt(-((__int128)(1) << 126) * 2) == fp256(fp64(-0x1p127)));
#endif

			// Conversion must use the underlying value even if unary operators are overloaded or deleted.
			DMibExpectTrue(fp64::fs_FromInt(EOverloaded_Three) == fp64(3.0));
			DMibExpectTrue(fp64::fs_FromInt(EOverloaded_MinusThree) == fp64(-3.0));
			DMibExpectTrue(fp64::fs_FromInt(EDeleted_MinusThree) == fp64(-3.0));

			// The minimum wchar_t is zero on Windows and outside the finite fp16 range on platforms with signed 32-bit wchar_t.
			wchar_t const LowestWide = std::numeric_limits<wchar_t>::min();

			DMibExpectTrue(fp16::fs_FromInt(LowestWide) == (LowestWide < 0 ? fp16::fs_NegInf() : fp16::fs_Zero()));

			fp256 const LowWide = fp256::fs_FromInt(wchar_t(-42));

			DMibExpectTrue(LowWide == fp256(fp64(double(wchar_t(-42)))));
			DMibExpectTrue(fp256::fs_FromInt(char32_t(0xffffffff)) == fp256(fp64(4294967295.0)));
			DMibExpectTrue(fp256::fs_FromInt(char16_t(0xffff)) == fp256(fp64(65535.0)));
			DMibExpectTrue(fp256::fs_FromInt(char8_t(0xff)) == fp256(fp64(255.0)));
			DMibExpectTrue(fp256::fs_FromInt(static_cast<signed char>(-42)) == fp256(fp64(-42.0)));
			DMibExpectTrue(fp256::fs_FromInt(static_cast<long>(-42)) == fp256(fp64(-42.0)));
			DMibExpectTrue(fp256::fs_FromInt(true) == fp256::fs_One());
			DMibExpectTrue(fp256::fs_FromInt(int128(-42)) == fp256(fp64(-42.0)));
			DMibExpectTrue(fp64::fs_FromInt(int128(-42)) == fp64(-42.0));
			DMibExpectTrue(fp256::fs_FromInt(int128(-1)) == fp256(fp64(-1.0)));
			DMibExpectTrue(fp256::fs_FromInt(NMib::TCLimitsInt<int128>::mc_Min) == fp256(fp64(-0x1p127)));
			DMibExpectTrue(fp1024::fs_FromInt(int128(-1)) == fp1024(fp64(-1.0)));
			DMibExpectTrue(fp4096::fs_FromInt(int128(-1)) == fp4096(fp64(-1.0)));

			uint128 const LargestUnsigned = NMib::TCLimitsInt<uint128>::mc_Max;

			DMibExpectTrue(fp256::fs_FromInt(LargestUnsigned) + fp256::fs_One() == fp256(fp64(0x1p128)));
			DMibExpectTrue(fp1024::fs_FromInt(LargestUnsigned) + fp1024::fs_One() == fp1024(fp64(0x1p128)));
			DMibExpectTrue(fp4096::fs_FromInt(LargestUnsigned) + fp4096::fs_One() == fp4096(fp64(0x1p128)));
			DMibExpectTrue(fp4096::fs_FromInt(uint4096(1) << 100) == fp4096(fp64(0x1p100)));
			DMibExpectTrue(fp256::fs_FromInt(uint128(1) << 100) == fp256(fp64(0x1p100)));
			DMibExpectTrue(fp256::fs_FromInt((uint128(1) << 127) + uint128(1)).f_ToInt() == (fp256::CInteger(1) << 127) + fp256::CInteger(1));

			using CEmulatedFp80 = NMib::NNumeric::TCFloat<1, 15, 63, 0>;

			DMibExpectTrue(CEmulatedFp80::fs_FromInt((uint128(1) << 40) + (uint128(1) << 39)) == CEmulatedFp80(fp64(0x1.8p40)));
			DMibExpectTrue(CEmulatedFp80::fs_FromInt((uint128(1) << 100) + (uint128(1) << 99)) == CEmulatedFp80(fp64(0x1.8p100)));

			using CPadded = NMib::NNumeric::TCInt<int64, uint32>;

			DMibExpectTrue(fp256::fs_FromInt(CPadded(-1)) == fp256(fp64(-1.0)));
			DMibExpectTrue(fp256::fs_FromInt(CPadded(1) << 90) == fp256(fp64(0x1p90)));

			// The upper part starts at bit 96 even when alignment adds padding to the lower part.
			using CNestedPadded = NMib::NNumeric::TCInt<int128, NMib::NNumeric::TCInt<uint64, uint32>>;
			CNestedPadded HighBit(0);
			HighBit.m_Upper = int128(1) << 100;

			DMibExpectTrue(fp256::fs_FromInt(HighBit) == fp256(fp64(0x1p196)));
			DMibExpectTrue(fp256::fs_FromInt(CNestedPadded(-1)) == fp256(fp64(-1.0)));
			DMibExpectTrue(fp64::fs_FromInt(CNestedPadded(1) << 196) == fp64(0x1p196));

			for (aint iBit : {31, 32, 63, 64, 79, 80, 127, 128, 159})
			{
				DMibTestPath(NMib::NStr::CStr(NMib::NStr::CStr::CFormat("Bit {}") << iBit));
				fp64 Expected;
				Expected.f_SetAllBits(0, fp64::fs_GetExponentBits(iBit), 0);

				DMibExpect(fp64::fs_FromInt(uint160(1) << iBit), ==, Expected);
				DMibExpect(fp64::fs_FromInt(uint192(1) << iBit), ==, Expected);
				DMibExpect(fp64(fp32::fs_FromInt(uint192(1) << iBit)), ==, iBit < 128 ? Expected : fp64::fs_Inf());
			}

			int64 const Lowest = NMib::TCLimitsInt<int64>::mc_Min;

			DMibExpectTrue(fp8::fs_FromInt(Lowest) == fp8::fs_NegInf());
			DMibExpectTrue(fp8::fs_FromInt(uint256(1) << 255) == fp8::fs_Inf()); // The exponent 255 exceeds the range of int8
			DMibExpectTrue(fp128::fs_FromInt(Lowest).f_ToInt() == fp128::CInteger(Lowest));
			DMibExpectTrue(fp128::fs_FromInt(Lowest + 1).f_ToInt() == fp128::CInteger(Lowest + 1));
		};
		DMibTestSuite("Special Logarithm")
		{
			auto fCheck = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Float)
				{
					DMibTestPath(_Desc);

					pfp32 const Values[] =
						{
							std::numeric_limits<pfp32>::quiet_NaN()
							, -2.0f
							, -0.0f
							, 0.0f
							, 0.5f
							, 1.0f
							, 2.0f
							, std::numeric_limits<pfp32>::infinity()
						}
					;

					for (pfp32 Base : Values)
					{
						DMibTestPath("Base " + NMib::NStr::CStr::fs_ToStr(fp32(Base)));

						for (pfp32 Value : Values)
						{
							DMibTestPath(NMib::NStr::CStr::fs_ToStr(fp32(Value)));
							fp32 const Expected = fp32(Value).f_Log(fp32(Base));
							tf_CFloat const Result = tf_CFloat(fp32(Value)).f_Log(tf_CFloat(fp32(Base)));

							DMibExpect(Result.f_IsNan(), ==, Expected.f_IsNan());

							if (!Expected.f_IsNan())
								DMibExpectTrue(Result.f_GetAsInteger() == tf_CFloat(Expected).f_GetAsInteger());
						}
					}
				}
			;

			fCheck("fp8Emu", CIEEEFloat8Emu());
			fCheck("fp32Emu", CIEEEFloat32Emu());
			fCheck("fp64Emu", CIEEEFloat64Emu());
			fCheck("fp128", fp128());
			fCheck("fp80Emu", CIEEEFloat80Emu());
#ifdef DMibPCanDo_fp80
			fCheck("fp80", fp80());
#endif

			for (auto &[pName, Bits] : gc_PayloadNaNs)
			{
				DMibTestPath(pName);

				fp32 NaN;
				NaN.f_SetAsInteger(Bits);
				CIEEEFloat32Emu EmulatedNaN;
				EmulatedNaN.f_SetAsInteger(Bits);
				CIEEEFloat32Emu const EmulatedTwo = CIEEEFloat32Emu::fs_Two();

				DMibExpect(EmulatedNaN.f_Log(EmulatedTwo).f_GetAsInteger(), ==, Bits | 0x400000);
				DMibExpect(EmulatedTwo.f_Log(EmulatedNaN).f_GetAsInteger(), ==, Bits | 0x400000);
				DMibExpect(NaN.f_Log(fp32::fs_Two()).f_GetAsInteger(), ==, Bits | 0x400000);
				DMibExpect(fp32::fs_Two().f_Log(NaN).f_GetAsInteger(), ==, Bits | 0x400000);
			}
		};
		DMibTestSuite("NaN Operands")
		{
			auto fCheck = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Float)
				{
					DMibTestPath(_Desc);
					constexpr bool c_bBuiltIn = cIsSame<tf_CFloat, fp32>;

					auto fIsKept = [](tf_CFloat _NaN, tf_CFloat const &_Result) -> bool
						{
							using CInteger = typename tf_CFloat::CInteger;
							_NaN.f_SetMantissaBits(_NaN.f_GetMantissaBits() | (CInteger(1) << aint(tf_CFloat::mc_MantissaBits - 1)));

							return _Result.f_GetAsInteger() == _NaN.f_GetAsInteger();
						}
					;

					auto fCheckOperators = [&](tf_CFloat const &_Left, tf_CFloat const &_Right, tf_CFloat const &_Expected)
						{
							DMibExpectTrue(fIsKept(_Expected, _Left + _Right));
							DMibExpectTrue(fIsKept(_Expected, _Left - _Right));
							DMibExpectTrue(fIsKept(_Expected, _Left * _Right));
							DMibExpectTrue(fIsKept(_Expected, _Left / _Right));

							tf_CFloat Sum = _Left;
							Sum += _Right;
							tf_CFloat Difference = _Left;
							Difference -= _Right;
							tf_CFloat Product = _Left;
							Product *= _Right;
							tf_CFloat Quotient = _Left;
							Quotient /= _Right;

							DMibExpectTrue(fIsKept(_Expected, Sum));
							DMibExpectTrue(fIsKept(_Expected, Difference));
							DMibExpectTrue(fIsKept(_Expected, Product));
							DMibExpectTrue(fIsKept(_Expected, Quotient));
						}
					;

					for (auto &[pName, Bits] : gc_PayloadNaNs)
					{
						DMibTestPath(pName);
						tf_CFloat const NaN = fg_FromFloat32Bits<tf_CFloat>(Bits);

						DMibExpectTrue(fIsKept(NaN, NaN.f_Sqrt()));
						DMibExpectTrue(fIsKept(NaN, NaN.f_Floor()));
						DMibExpectTrue(fIsKept(NaN, NaN.f_Ceil()));

						if (!c_bBuiltIn || NaN.f_IsQNan()) // Native logarithms on macOS can leave a signaling NaN unchanged
						{
							DMibExpectTrue(fIsKept(NaN, NaN.f_LogN()));
							DMibExpectTrue(fIsKept(NaN, NaN.f_Log10()));
							DMibExpectTrue(fIsKept(NaN, NaN.f_Log2()));
						}

						// The fp32 encodings of 1.5, negative zero and positive infinity.
						for (uint32 OtherBits : {0x3fc00000u, 0x80000000u, 0x7f800000u})
						{
							DMibTestPath(NMib::NStr::CStr::fs_ToStr(fg_FromFloat32Bits<fp32>(OtherBits)));
							tf_CFloat const Other = fg_FromFloat32Bits<tf_CFloat>(OtherBits);

							{
								DMibTestPath("Left");
								fCheckOperators(NaN, Other, NaN);
							}
							{
								DMibTestPath("Right");
								fCheckOperators(Other, NaN, NaN);
							}
						}

						// Native instructions may propagate either operand when both are NaNs.
						if (c_bBuiltIn)
							continue;

						for (auto &[pRightName, RightBits] : gc_PayloadNaNs)
						{
							DMibTestPath(NMib::NStr::CStr("And ") + pRightName);
							fCheckOperators(NaN, fg_FromFloat32Bits<tf_CFloat>(RightBits ^ 0x30), NaN);
						}
					}
				}
			;

			fCheck("fp32", fp32());
			fCheck("fp32Emu", CIEEEFloat32Emu());
			fCheck("fp64Emu", CIEEEFloat64Emu());
			fCheck("fp128", fp128());

			auto fCheckMixedPower = []<typename tf_CNaN, typename tf_COther>(NMib::NStr::CStr const &_Desc, tf_CNaN const &_NaNType, tf_COther const &_OtherType)
				{
					DMibTestPath("Power " + _Desc);
					using CResult = decltype(tf_CNaN().f_Pow(tf_COther()));

					// Native pow can choose the NaN sign and payload. Check the type as well as mc_bIsBuiltIn because
					// emulated arithmetic can use native storage.
					auto fIsNaN = []<typename tf_CFloat, typename tf_CInteger>(tf_CFloat const &_Result, tf_CInteger const &_Expected) -> bool
						{
							if constexpr (tf_CFloat::mc_bIsBuiltIn && (cIsSame<tf_CFloat, fp32> || cIsSame<tf_CFloat, fp64> || cIsSame<tf_CFloat, fp80>))
								return _Result.f_IsQNan();
							else
								return _Result.f_GetAsInteger() == _Expected;
						}
					;

					tf_COther const Zero = tf_COther::fs_Zero();
					tf_COther const One = tf_COther::fs_One();

					for (auto &[pName, Bits] : gc_PayloadNaNs)
					{
						DMibTestPath(pName);
						tf_CNaN const NaN = fg_FromFloat32Bits<tf_CNaN>(Bits);
						auto const Quiet = fg_FromFloat32Bits<CResult>(Bits | 0x400000).f_GetAsInteger();
						auto const Identity = NaN.f_IsSNan() ? Quiet : CResult::fs_One().f_GetAsInteger();

						DMibExpectTrue(NaN.f_Pow(Zero).f_GetAsInteger() == Identity);
						DMibExpectTrue(NaN.f_Pow(-Zero).f_GetAsInteger() == Identity);
						DMibExpectTrue(One.f_Pow(NaN).f_GetAsInteger() == Identity);
						DMibExpectTrue(Zero.f_Exp(NaN).f_GetAsInteger() == Identity);
						DMibExpectTrue((-Zero).f_Exp(NaN).f_GetAsInteger() == Identity);
						DMibExpectTrue(NaN.f_Exp(One).f_GetAsInteger() == Identity);
						DMibExpectTrue(fIsNaN(NaN.f_Pow(One), Quiet));

						// Emulated powers propagate the exponent's NaN when both operands are NaNs.
						tf_COther const SignalingNaN = fg_FromFloat32Bits<tf_COther>(0xffa00012);
						auto const OtherQuiet = fg_FromFloat32Bits<CResult>(0xffe00012).f_GetAsInteger();

						DMibExpectTrue(fIsNaN(NaN.f_Pow(SignalingNaN), OtherQuiet));
						DMibExpectTrue(fIsNaN(SignalingNaN.f_Pow(NaN), Quiet));
						DMibExpectTrue(fIsNaN(NaN.f_Exp(SignalingNaN), Quiet));
					}
				}
			;

			fCheckMixedPower("fp32Emu and fp64Emu", CIEEEFloat32Emu(), CIEEEFloat64Emu());
			fCheckMixedPower("fp64Emu and fp32Emu", CIEEEFloat64Emu(), CIEEEFloat32Emu());
			fCheckMixedPower("fp32Emu and fp128", CIEEEFloat32Emu(), fp128());
			fCheckMixedPower("fp32 and fp64", fp32(), fp64());
			fCheckMixedPower("fp64 and fp32", fp64(), fp32());
			fCheckMixedPower("fp32Emu and fp64", CIEEEFloat32Emu(), fp64());
			fCheckMixedPower("fp32 and fp32Emu", fp32(), CIEEEFloat32Emu());
			fCheckMixedPower("fp32Emu and fp32", CIEEEFloat32Emu(), fp32());
			fCheckMixedPower("fp32 and fp80", fp32(), fp80());
			fCheckMixedPower("fp80 and fp32", fp80(), fp32());

			auto fCheckRoundedIdentity = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat const &_Type)
				{
					DMibTestPath("Rounded Identity " + _Desc);
					NMib::NNumeric::TCFloat<1, 10, 21, 0> const RoundsToZero(fp64(0x1p-200));
					NMib::NNumeric::TCFloat<1, 5, 26, 0> const RoundsToOne(fp64(0x1.0000004p0));

					DMibExpect(tf_CFloat(RoundsToZero).f_GetAsInteger(), ==, 0u);
					DMibExpect(tf_CFloat(RoundsToOne).f_GetAsInteger(), ==, tf_CFloat::fs_One().f_GetAsInteger());
					DMibExpectFalse(RoundsToZero.f_GetAsInteger() == 0);
					DMibExpectFalse(RoundsToOne.f_GetAsInteger() == decltype(RoundsToOne)::fs_One().f_GetAsInteger());

					for (auto &[pName, Bits] : gc_PayloadNaNs)
					{
						DMibTestPath(pName);
						tf_CFloat const NaN = fg_FromFloat32Bits<tf_CFloat>(Bits);
						uint32 const Identity = NaN.f_IsSNan() ? Bits | 0x400000 : tf_CFloat::fs_One().f_GetAsInteger();

						DMibExpect(NaN.f_Pow(RoundsToZero).f_GetAsInteger(), ==, Identity);
						DMibExpect(NaN.f_Exp(RoundsToOne).f_GetAsInteger(), ==, Identity);
					}
				}
			;

			fCheckRoundedIdentity("fp32", fp32());
			fCheckRoundedIdentity("fp32Emu", CIEEEFloat32Emu());

			// For equal storage sizes the left operand determines the result format, including the available payload bits.
			auto fCheckSameSizePower = []<typename tf_CNaN, typename tf_COther>(NMib::NStr::CStr const &_Desc, tf_CNaN const &_NaNType, tf_COther const &_OtherType)
				{
					DMibTestPath("Same Size " + _Desc);
					static_assert(sizeof(tf_CNaN) == sizeof(tf_COther));
					using CInteger = typename tf_CNaN::CInteger;
					using COtherInteger = typename tf_COther::CInteger;

					tf_COther const Zero = tf_COther::fs_Zero();
					tf_COther const One = tf_COther::fs_One();
					CInteger const Exponent = (CInteger(1) << aint(tf_CNaN::mc_ExponentBits)) - CInteger(1);
					CInteger const QuietBit = CInteger(1) << aint(tf_CNaN::mc_MantissaBits - 1);

					for (aint iSign = 0; iSign <= tf_CNaN::mc_SignBits; ++iSign)
					{
						DMibTestPath(iSign ? "Negative" : "Positive");
						tf_CNaN NaN;
						NaN.f_SetAllBits(CInteger(iSign), Exponent, CInteger(1));
						tf_CNaN Quiet;
						Quiet.f_SetAllBits(CInteger(iSign), Exponent, QuietBit | CInteger(1));
						tf_COther OtherQuiet(NaN);
						OtherQuiet.f_SetMantissaBits(OtherQuiet.f_GetMantissaBits() | (COtherInteger(1) << aint(tf_COther::mc_MantissaBits - 1)));

						DMibExpect(NaN.f_Pow(Zero).f_GetAsInteger(), ==, Quiet.f_GetAsInteger());
						DMibExpect(NaN.f_Exp(One).f_GetAsInteger(), ==, Quiet.f_GetAsInteger());
						DMibExpect(NaN.f_Exp(tf_COther::fs_SNan()).f_GetAsInteger(), ==, Quiet.f_GetAsInteger());
						DMibExpect(One.f_Pow(NaN).f_GetAsInteger(), ==, OtherQuiet.f_GetAsInteger());
						DMibExpect(Zero.f_Exp(NaN).f_GetAsInteger(), ==, OtherQuiet.f_GetAsInteger());
					}
				}
			;

			using CFloatLargeMantissa = NMib::NNumeric::TCFloat<1, 5, 26, 0>;
			using CFloatSignless = NMib::NNumeric::TCFloat<0, 9, 23, 0>;
			using CFloatSmallMantissa = NMib::NNumeric::TCFloat<1, 6, 9, 0>;
			using CFloat16 = NMib::NNumeric::TCFloat<1, 5, 10, 0>;

			fCheckSameSizePower("26 mantissa bits and fp32Emu", CFloatLargeMantissa(), CIEEEFloat32Emu());
			fCheckSameSizePower("fp32Emu and 26 mantissa bits", CIEEEFloat32Emu(), CFloatLargeMantissa());
			fCheckSameSizePower("fp32Emu and signless", CIEEEFloat32Emu(), CFloatSignless());
			fCheckSameSizePower("Signless and fp32Emu", CFloatSignless(), CIEEEFloat32Emu());
			fCheckSameSizePower("10 and 9 mantissa bits", CFloat16(), CFloatSmallMantissa());
			fCheckSameSizePower("9 and 10 mantissa bits", CFloatSmallMantissa(), CFloat16());

			for (auto &[pName, Bits] : gc_PayloadNaNs)
			{
				DMibTestPath(NMib::NStr::CStr("Same Type ") + pName);
				fp32 const NaN = fg_FromFloat32Bits<fp32>(Bits);
				fp32 const Zero = fp32::fs_Zero();
				fp32 const One = fp32::fs_One();

				DMibExpect(NaN.f_Pow<>(Zero).f_GetAsInteger(), ==, NaN.f_Pow(Zero).f_GetAsInteger());
				DMibExpect(One.f_Pow<>(NaN).f_GetAsInteger(), ==, One.f_Pow(NaN).f_GetAsInteger());
				DMibExpect(NaN.f_Exp<>(One).f_GetAsInteger(), ==, NaN.f_Exp(One).f_GetAsInteger());
				DMibExpect(Zero.f_Exp<>(NaN).f_GetAsInteger(), ==, Zero.f_Exp(NaN).f_GetAsInteger());
			}
		};
		DMibTestSuite("Almost Equal")
		{
			auto fCheck = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Float)
				{
					DMibTestPath(_Desc);

					tf_CFloat const Zero = tf_CFloat::fs_Zero();
					tf_CFloat const One = tf_CFloat::fs_One();
					tf_CFloat const Epsilon = tf_CFloat::fs_Epsilon();
					tf_CFloat const Infinity = tf_CFloat::fs_Inf();
					tf_CFloat const Smallest = tf_CFloat::fs_SmallestDenormal();

					DMibExpectTrue(Zero.f_AlmostEqual(-Zero, 0));
					DMibExpectTrue((-Zero).f_AlmostEqual(Zero, 0));
					DMibExpectFalse(One.f_AlmostEqual(-One));
					DMibExpectFalse((-One).f_AlmostEqual(One, 0));
					DMibExpectFalse(Infinity.f_AlmostEqual(-Infinity));
					DMibExpectFalse(Smallest.f_AlmostEqual(-Smallest));
					DMibExpectFalse(Smallest.f_AlmostEqual(-Zero));

					DMibExpectTrue(One.f_AlmostEqual(One, 0));
					DMibExpectTrue((-One).f_AlmostEqual(-One, 0));
					DMibExpectTrue(One.f_AlmostEqual(One + Epsilon));
					DMibExpectTrue((One + Epsilon).f_AlmostEqual(One));
					DMibExpectFalse(One.f_AlmostEqual(One + Epsilon, 0));
					DMibExpectFalse(One.f_AlmostEqual(One + Epsilon + Epsilon));
					DMibExpectTrue(One.f_AlmostEqual(One + Epsilon + Epsilon, 2));
					DMibExpectFalse(One.f_AlmostEqual(One - Epsilon));
					DMibExpectTrue((One - Epsilon).f_AlmostEqual(One, 2));
					DMibExpectFalse(One.f_AlmostEqual(tf_CFloat::fs_Two()));

					using CInteger = typename tf_CFloat::CInteger;
					tf_CFloat BelowOne = One;
					BelowOne.f_SetAllBits(One.f_GetSignBits(), One.f_GetExponentBits() - CInteger(1), CInteger((CInteger(1) << aint(tf_CFloat::mc_MantissaBits)) - CInteger(1)));

					DMibExpectTrue(One.f_AlmostEqual(BelowOne));
					DMibExpectTrue(BelowOne.f_AlmostEqual(One));
					DMibExpectFalse(One.f_AlmostEqual(BelowOne, 0));
					DMibExpectFalse(tf_CFloat::fs_Two().f_AlmostEqual(BelowOne));

					umint const nMantissaBits = tf_CFloat::mc_MantissaBits;
					tf_CFloat const Two = tf_CFloat::fs_Two();
					tf_CFloat const Four = Two + Two;

					DMibExpectFalse(One.f_AlmostEqual(Two, nMantissaBits));
					DMibExpectTrue(One.f_AlmostEqual(Two, nMantissaBits + 1));
					DMibExpectTrue(Two.f_AlmostEqual(BelowOne + BelowOne, nMantissaBits));
					DMibExpectTrue(One.f_AlmostEqual(Two - Epsilon, nMantissaBits));

					// Just above a power of two, each step adds two units at the smaller exponent.
					tf_CFloat const OneAndHalf(fp64(1.5));

					DMibExpectFalse(OneAndHalf.f_AlmostEqual(BelowOne, nMantissaBits));
					DMibExpectFalse(BelowOne.f_AlmostEqual(OneAndHalf, nMantissaBits));
					DMibExpectTrue(OneAndHalf.f_AlmostEqual(BelowOne, nMantissaBits + 1));
					DMibExpectTrue((OneAndHalf - Epsilon).f_AlmostEqual(BelowOne, nMantissaBits));
					DMibExpectTrue(BelowOne.f_AlmostEqual(OneAndHalf - Epsilon, nMantissaBits));
					DMibExpectTrue((One + Epsilon).f_AlmostEqual(BelowOne, 2));
					DMibExpectFalse((One + Epsilon).f_AlmostEqual(One - Epsilon, 2));

					DMibExpectFalse(One.f_AlmostEqual(Four, nMantissaBits));
					DMibExpectFalse(One.f_AlmostEqual(Four, nMantissaBits + 1));
					DMibExpectTrue(One.f_AlmostEqual(Four, nMantissaBits + 2));
					DMibExpectFalse(tf_CFloat::fs_LimitMax().f_AlmostEqual(-tf_CFloat::fs_Smallest(), nMantissaBits));
					DMibExpectFalse(One.f_AlmostEqual(-One, nMantissaBits + 2));

					DMibExpectFalse(Zero.f_AlmostEqual(Smallest));
					DMibExpectFalse(Infinity.f_AlmostEqual(Zero));
					DMibExpectTrue(Infinity.f_AlmostEqual(Infinity, 0));
					DMibExpectTrue((-Infinity).f_AlmostEqual(-Infinity, 0));
					DMibExpectFalse(Infinity.f_AlmostEqual(tf_CFloat::fs_LimitMax()));
					DMibExpectFalse(tf_CFloat::fs_LimitMax().f_AlmostEqual(Infinity, 1000));
					DMibExpectFalse(tf_CFloat::fs_QNan().f_AlmostEqual(tf_CFloat::fs_QNan()));
				}
			;

			fCheck("fp32", fp32());
			fCheck("fp32Emu", CIEEEFloat32Emu());
			fCheck("fp64", fp64());
			fCheck("fp64Emu", CIEEEFloat64Emu());
			fCheck("fp80", fp80());
			fCheck("fp128", fp128());
			fCheck("fp256", fp256());
			fCheck("fp512", fp512());
			fCheck("Unused bit", NMib::NNumeric::TCFloat<1, 8, 22, 0>());

			auto fCheckLarge = []<typename tf_CFloat>(NMib::NStr::CStr const &_Desc, tf_CFloat _Float)
				{
					DMibTestPath("Large " + _Desc);
					tf_CFloat const One = tf_CFloat::fs_One();
					tf_CFloat const Large(fp64(0x1p10));
					tf_CFloat const Farthest(fp64(0x1p40));
					tf_CFloat const NeedsAllBits(fp64(0x1.8p40));
					tf_CFloat const TooFar(fp64(0x1p41));

					DMibExpectFalse(One.f_AlmostEqual(Large, 32));
					DMibExpectTrue(One.f_AlmostEqual(Large, 33));
					DMibExpectTrue(Large.f_AlmostEqual(One, 40));
					DMibExpectFalse(One.f_AlmostEqual(Farthest, 62));
					DMibExpectTrue(One.f_AlmostEqual(Farthest, 63));
					DMibExpectTrue(One.f_AlmostEqual(Farthest, 64));
					DMibExpectTrue(One.f_AlmostEqual(Farthest, 1000));
					DMibExpectFalse(One.f_AlmostEqual(NeedsAllBits, 63));
					DMibExpectTrue(One.f_AlmostEqual(NeedsAllBits, 64));
					DMibExpectTrue(One.f_AlmostEqual(NeedsAllBits, 1000));
					DMibExpectFalse(One.f_AlmostEqual(TooFar, 1000));
				}
			;

			fCheckLarge("fp32", fp32());
			fCheckLarge("fp32Emu", CIEEEFloat32Emu());

			// The exponent gap between zero and the largest finite value fits in int64. The gap to infinity would overflow.
			using CLargeExponent = NMib::NNumeric::TCFloat<0, 63, 1, 0>;

			DMibExpectFalse(CLargeExponent::fs_LimitMax().f_AlmostEqual(CLargeExponent::fs_Zero()));
			DMibExpectFalse(CLargeExponent::fs_Zero().f_AlmostEqual(CLargeExponent::fs_LimitMax(), 1000));

			DMibExpectFalse(CLargeExponent::fs_Inf().f_AlmostEqual(CLargeExponent::fs_Zero()));
			DMibExpectFalse(CLargeExponent::fs_Zero().f_AlmostEqual(CLargeExponent::fs_Inf()));
			DMibExpectFalse(CLargeExponent::fs_Inf().f_AlmostEqual(CLargeExponent::fs_Zero(), 2));
			DMibExpectFalse(CLargeExponent::fs_Zero().f_AlmostEqual(CLargeExponent::fs_Inf(), 2));

			// Alignment can use the sign bit of the 32-bit integer.
			using CLargeMantissa = NMib::NNumeric::TCFloat<0, 2, 30, 0>;

			DMibExpectFalse(CLargeMantissa::fs_Two().f_AlmostEqual(CLargeMantissa::fs_One()));
			DMibExpectFalse(CLargeMantissa::fs_One().f_AlmostEqual(CLargeMantissa::fs_Two(), 30));
			DMibExpectTrue(CLargeMantissa::fs_One().f_AlmostEqual(CLargeMantissa::fs_Two(), 31));
			DMibExpectTrue(CLargeMantissa::fs_One().f_AlmostEqual(CLargeMantissa::fs_Two(), 1000));

			// A larger gap requires more than 32 bits even with unsigned arithmetic.
			DMibExpectFalse(CLargeMantissa::fs_Two().f_AlmostEqual(CLargeMantissa::fs_Half(), 31));
			DMibExpectTrue(CLargeMantissa::fs_Two().f_AlmostEqual(CLargeMantissa::fs_Half(), 32));
			DMibExpectTrue(CLargeMantissa::fs_Half().f_AlmostEqual(CLargeMantissa::fs_Two(), 32));
		};
		DMibTestSuite("Floor And Ceil")
		{
			// The spacing between consecutive values reaches 1 at exponent mc_MantissaBits.
			auto fCheck = []<typename tf_CFloat, typename tf_CEmulated>(NMib::NStr::CStr const &_Desc, tf_CFloat _Value, tf_CEmulated _Emulated)
				{
					using namespace NMib::NStr;

					using CInteger = typename tf_CFloat::CInteger;
					using CUnsignedInteger = typename tf_CFloat::CUnsignedInteger;

					CInteger const One(1);
					CInteger const AllBits = (One << tf_CFloat::mc_MantissaBits) - One;

					DMibTestPath(_Desc);
					for (aint Offset = -2; Offset <= 2; ++Offset)
					{
						DMibTestPath("Exponent {}"_f << Offset);
						for (auto Mantissa : {CInteger(0), One, CInteger(2), CInteger(3), CInteger(AllBits - One), AllBits})
						{
							DMibTestPath("Mantissa {}"_f << Mantissa);
							for (aint Sign = 0; Sign < 2; ++Sign)
							{
								DMibTestPath("Sign {}"_f << Sign);
								_Value.f_SetAllBits(Sign, tf_CFloat::fs_GetExponentBits(CInteger(tf_CFloat::mc_MantissaBits + Offset)), Mantissa);
								_Emulated.f_SetAsInteger(_Value.f_GetAsInteger());

								DMibExpect(CUnsignedInteger(_Emulated.f_Floor().f_GetAsInteger()), ==, CUnsignedInteger(_Value.f_Floor().f_GetAsInteger()));
								DMibExpect(CUnsignedInteger(_Emulated.f_Ceil().f_GetAsInteger()), ==, CUnsignedInteger(_Value.f_Ceil().f_GetAsInteger()));
							}
						}
					}
				}
			;

			fCheck("fp32", fp32(), CIEEEFloat32Emu());
			fCheck("fp64", fp64(), CIEEEFloat64Emu());

			CIEEEFloat8Emu const Half = CIEEEFloat8Emu::fs_Half();

			DMibExpect((-Half).f_Ceil().f_GetAsInteger(), ==, (-CIEEEFloat8Emu::fs_Zero()).f_GetAsInteger());
			DMibExpect(Half.f_Ceil().f_GetAsInteger(), ==, CIEEEFloat8Emu::fs_One().f_GetAsInteger());
			DMibExpect((-Half).f_Floor().f_GetAsInteger(), ==, (-CIEEEFloat8Emu::fs_One()).f_GetAsInteger());
			DMibExpect(Half.f_Floor().f_GetAsInteger(), ==, CIEEEFloat8Emu::fs_Zero().f_GetAsInteger());
		};
#if !defined(DCompiler_MSVC_Workaround) && !defined(DCompiler_clang_cl) && !defined(DPlatformFamily_Linux)
		DMibTestCategory("Compare Emulate")
		{
#	if defined(DMibPCanDo_fp32)
			DMibTestSuite("fp32")
			{
				f_CompareEmulate<fp32, CIEEEFloat32Emu>();
			};
#	endif
#	if defined(DMibPCanDo_fp64)
			DMibTestSuite("fp64")
			{
				f_CompareEmulate<fp64, CIEEEFloat64Emu>();
			};
#	endif
#	if defined(DMibPCanDo_fp80)
			DMibTestSuite("fp80")
			{
				f_CompareEmulate<fp80, CIEEEFloat80Emu>();
			};
#	endif
		};
#endif
	}

	DMibTestRegister(CFloat_Tests, Malterlib::Numeric);
}
