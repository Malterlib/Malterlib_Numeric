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
				auto ResultEmu = fs_ConvertValue(_fFunctor(tf_CEmulateFloat(_Value0), tf_CEmulateFloat(_Value1)));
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
		DMibTestSuite("Multiply")
		{
			fs_TestAll<TCMultiply>();
		};
		DMibTestSuite("Divide")
		{
			fs_TestAll<TCDivide>();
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
