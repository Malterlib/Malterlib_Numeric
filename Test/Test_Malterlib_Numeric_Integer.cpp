// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

using namespace NMib::NNumeric;

// Constant evaluation rejects out-of-range shifts and signed overflow in individual parts.
static_assert((TCInt<int64, uint32>(-1) >> 95) == TCInt<int64, uint32>(-1));
static_assert(((TCInt<int64, uint32>(1) << 90) >> 90) == TCInt<int64, uint32>(1));
static_assert(((TCInt<int64, uint32>(1) << 90) >> 91) == TCInt<int64, uint32>(0));
static_assert(((TCInt<int64, uint32>(1) << 90) >> 127) == TCInt<int64, uint32>(0));
static_assert(int256(TCInt<int64, uint32>(-1)) == int256(-1));
static_assert(int256(TCInt<int64, uint32>(1) << 90) == int256(1) << 90);
static_assert((TCInt<int64, uint32>(-1) >> uaint(-1)) == TCInt<int64, uint32>(-1));
static_assert((TCInt<int64, uint32>(1) >> uaint(-1)) == TCInt<int64, uint32>(0));
static_assert((TCInt<int64, uint32>(1) << uaint(-1)) == TCInt<int64, uint32>(0));
static_assert((int256(-1) >> 256) == int256(-1));
static_assert((uint256(1) << 256) == uint256(0));

static_assert(NMib::TCLimitsInt<uint80>::mc_Max * NMib::TCLimitsInt<uint80>::mc_Max == uint80(1));
static_assert(NMib::TCLimitsInt<uint160>::mc_Max * NMib::TCLimitsInt<uint160>::mc_Max == uint160(1));
static_assert(NMib::TCLimitsInt<uint256>::mc_Max * NMib::TCLimitsInt<uint256>::mc_Max == uint256(1));
static_assert(NMib::TCLimitsInt<int256>::mc_Min * int256(0) == int256(0));
static_assert(NMib::TCLimitsInt<int256>::mc_Min * int256(1) == NMib::TCLimitsInt<int256>::mc_Min);
static_assert((-(int96(1) << 94)) * int96(2) == NMib::TCLimitsInt<int96>::mc_Min);
static_assert(int80(-3) * int80(5) == int80(-15));
static_assert(int160(-3) * int160(-5) == int160(15));
static_assert((int192(-1) << 100) * (int192(1) << 60) == (int192(-1) << 160));

// Eight-byte alignment gives the lower part 32 padding bits.
using CNestedPadded = TCInt<int128, TCInt<uint64, uint32>>;
static_assert(CNestedPadded::mc_LowerBits == 96);
static_assert((((CNestedPadded(1) << 100) - CNestedPadded(1)) >> 95) == CNestedPadded(31));
static_assert(((CNestedPadded(1) << 196) >> 196) == CNestedPadded(1));
static_assert(((CNestedPadded(1) << 95) + (CNestedPadded(1) << 95)) == (CNestedPadded(1) << 96));
static_assert(int256(CNestedPadded(-1)) == int256(-1));
static_assert(int256(CNestedPadded(1) << 196) == int256(1) << 196);

namespace
{
	struct CInt_Tests : public NMib::NTest::CTest
	{
		template <typename t_CInt>
		struct TCAddition
		{
			void operator () ();

		private:
			void fp_Test();
		};

		template <typename t_CInt>
		struct TCSubtration
		{
			void operator () ();

		private:
			void fp_Test();
		};

		template <typename t_CInt>
		struct TCShiftLeft
		{
			void operator () ();
		};

		template <typename t_CInt>
		struct TCShiftRight
		{
			void operator () ();
		};

		template <template <typename t_CFloat00> class tf_TCTestTemplate>
		void f_TestAll();

		void f_DoTests();
	};

	template <typename t_CInt>
	void CInt_Tests::TCAddition<t_CInt>::operator () ()
	{
		DMibTestPath("Addition");
		this->fp_Test();
	}

	template <typename t_CInt>
	void CInt_Tests::TCAddition<t_CInt>::fp_Test()
	{
		DMibTest(DMibExpr(t_CInt(0) + t_CInt(1)) == DMibExpr(t_CInt(1)));
	}

	template <typename t_CInt>
	void CInt_Tests::TCSubtration<t_CInt>::operator () ()
	{
		DMibTestPath("Subtraction");
		this->fp_Test();
	}

	template <typename t_CInt>
	void CInt_Tests::TCSubtration<t_CInt>::fp_Test()
	{
		DMibTest(DMibExpr(t_CInt(2) - t_CInt(1)) == DMibExpr(t_CInt(1)));
	}

	template <typename t_CInt>
	void CInt_Tests::TCShiftLeft<t_CInt>::operator () ()
	{
		umint nBits = sizeof(t_CInt) * 8;
		t_CInt TestNumberBase = 0;
		auto fTestNumberBase = [&]() -> t_CInt
			{
				NMib::NStr::CStr StartNumber = "0x";
				aint Num = 9;
				for (umint iBit = 0; iBit < nBits; iBit += 4)
				{
					StartNumber += NMib::NStr::CStr::fs_ToStr("{nfh}", Num);
					++Num;
					if (Num >= 16)
						Num = 1;
				}
				return NMib::NStr::fg_StrToInt(StartNumber.f_GetStr(), t_CInt(-1));
			}
		;
		for (umint iShift = 0; iShift < nBits; iShift += 4)
		{
			DMibTestPath(NMib::NStr::CStr::CFormat("{}") << iShift);
			{
				if (!TestNumberBase)
					TestNumberBase = fTestNumberBase();
				t_CInt Shifted = TestNumberBase << uaint(iShift);

				aint Num = 9;
				NMib::NStr::CStr ShouldBeNumber;
				for (umint iBit = 0; iBit < iShift; iBit += 4)
				{
					++Num;
					if (Num >= 16)
						Num = 1;
				}
				for (umint iBit = iShift; iBit < nBits; iBit += 4)
				{
					ShouldBeNumber += NMib::NStr::CStr::fs_ToStr("{nfh}", Num);
					++Num;
					if (Num >= 16)
						Num = 1;
				}
				for (umint iBit = 0; iBit < iShift; iBit += 4)
					ShouldBeNumber += "0";
				t_CInt CorrectShifted = NMib::NStr::fg_StrToInt(("0x" + ShouldBeNumber).f_GetStr(), t_CInt(-1));
				DMibTest(DMibExpr(Shifted) == DMibExpr(CorrectShifted));
			};
		}
	}

	template <typename t_CInt>
	void CInt_Tests::TCShiftRight<t_CInt>::operator () ()
	{
		umint nBits = sizeof(t_CInt) * 8;
		t_CInt TestNumberBase = 0;
		auto fTestNumberBase = [&]() -> t_CInt
			{
				NMib::NStr::CStr StartNumber = "0x";
				aint Num = 9;
				for (umint iBit = 0; iBit < nBits; iBit += 4)
				{
					StartNumber += NMib::NStr::CStr::fs_ToStr("{nfh}", Num);
					++Num;
					if (Num >= 16)
						Num = 1;
				}
				return NMib::NStr::fg_StrToInt(StartNumber.f_GetStr(), t_CInt(-1));
			}
		;
		for (umint iShift = 0; iShift < nBits; iShift += 4)
		{
			DMibTestPath(NMib::NStr::CStr::CFormat("{}") << iShift);
			{
				if (!TestNumberBase)
					TestNumberBase = fTestNumberBase();

				t_CInt Shifted = TestNumberBase >> uaint(iShift);

				aint Num = 9;
				NMib::NStr::CStr ShouldBeNumber;
				for (umint iBit = 0; iBit < iShift; iBit += 4)
				{
					if constexpr (NMib::NTraits::cIsSigned<t_CInt>)
						ShouldBeNumber += "F";
					else
						ShouldBeNumber += "0";
				}
				for (umint iBit = iShift; iBit < nBits; iBit += 4)
				{
					ShouldBeNumber += NMib::NStr::CStr::fs_ToStr("{nfh}", Num);
					++Num;
					if (Num >= 16)
						Num = 1;
				}
				t_CInt CorrectShifted = NMib::NStr::fg_StrToInt(("0x" + ShouldBeNumber).f_GetStr(), t_CInt(-1));
				DMibTest(DMibExpr(Shifted) == DMibExpr(CorrectShifted));
			};
		}
	}

	template <template <typename t_CFloat00> class tf_TCTestTemplate>
	void CInt_Tests::f_TestAll()
	{
		{
			DMibTestPath("int8");
			tf_TCTestTemplate<int8>()();
		}
		{
			DMibTestPath("int16");
			tf_TCTestTemplate<int16>()();
		}
		{
			DMibTestPath("int32");
			tf_TCTestTemplate<int32>()();
		}
		{
			DMibTestPath("int64");
			tf_TCTestTemplate<int64>()();
		}
		{
			DMibTestPath("int80");
			tf_TCTestTemplate<int80>()();
		}
		{
			DMibTestPath("int96");
			tf_TCTestTemplate<int96>()();
		}
		{
			DMibTestPath("int128");
			tf_TCTestTemplate<int128>()();
		}
		{
			DMibTestPath("int160");
			tf_TCTestTemplate<int160>()();
		}
		{
			DMibTestPath("int192");
			tf_TCTestTemplate<int192>()();
		}
		{
			DMibTestPath("int256");
			tf_TCTestTemplate<int256>()();
		}
		{
			DMibTestPath("int320");
			tf_TCTestTemplate<int320>()();
		}
		{
			DMibTestPath("int384");
			tf_TCTestTemplate<int384>()();
		}
		{
			DMibTestPath("int512");
			tf_TCTestTemplate<int512>()();
		}
		{
			DMibTestPath("int1024");
			tf_TCTestTemplate<int1024>()();
		}
#if 0
		{
			DMibTestPath("int2048");
			tf_TCTestTemplate<int2048>()();
		}
		{
			DMibTestPath("int4096");
			tf_TCTestTemplate<int4096>()();
		}
#endif
		{
			DMibTestPath("uint8");
			tf_TCTestTemplate<uint8>()();
		}
		{
			DMibTestPath("uint16");
			tf_TCTestTemplate<uint16>()();
		}
		{
			DMibTestPath("uint32");
			tf_TCTestTemplate<uint32>()();
		}
		{
			DMibTestPath("uint64");
			tf_TCTestTemplate<uint64>()();
		}
		{
			DMibTestPath("uint80");
			tf_TCTestTemplate<uint80>()();
		}
		{
			DMibTestPath("uint96");
			tf_TCTestTemplate<uint96>()();
		}
		{
			DMibTestPath("uint128");
			tf_TCTestTemplate<uint128>()();
		}
		{
			DMibTestPath("uint160");
			tf_TCTestTemplate<uint160>()();
		}
		{
			DMibTestPath("uint192");
			tf_TCTestTemplate<uint192>()();
		}
		{
			DMibTestPath("uint256");
			tf_TCTestTemplate<uint256>()();
		}
		{
			DMibTestPath("uint512");
			tf_TCTestTemplate<uint512>()();
		}
		{
			DMibTestPath("uint1024");
			tf_TCTestTemplate<uint1024>()();
		}
#if 0
		{
			DMibTestPath("uint2048");
			tf_TCTestTemplate<uint2048>()();
		}
		{
			DMibTestPath("uint4096");
			tf_TCTestTemplate<uint4096>()();
		}
#endif
	}

	void CInt_Tests::f_DoTests()
	{
		DMibTestSuite("Volatile")
		{
			using CSigned = TCInt<int64, uint64>;

			int64 volatile Volatile = -5;
			CSigned const Constructed(Volatile);
			CSigned Assigned;
			Assigned = Volatile;

			DMibExpectTrue(Constructed == -CSigned(5));
			DMibExpectTrue(Assigned == -CSigned(5));

			wchar_t volatile VolatileWideChar = wchar_t(-42);
			int256 AssignedWideChar;
			AssignedWideChar = VolatileWideChar;

			DMibExpectTrue(int256(wchar_t(-42)) == int256(int64(wchar_t(-42))));
			DMibExpectTrue(int256(VolatileWideChar) == int256(int64(wchar_t(-42))));
			DMibExpectTrue(AssignedWideChar == int256(int64(wchar_t(-42))));

#ifdef __SIZEOF_INT128__
			using CUnsigned = TCInt<uint64, uint64>;

			__int128 volatile VolatileWide = -((__int128)(1) << 90);
			unsigned __int128 volatile VolatileUnsignedWide = (unsigned __int128)(1) << 90;

			CSigned const ConstructedWide(VolatileWide);
			CSigned AssignedWide;
			AssignedWide = VolatileWide;

			CUnsigned const ConstructedUnsignedWide(VolatileUnsignedWide);
			CUnsigned AssignedUnsignedWide;
			AssignedUnsignedWide = VolatileUnsignedWide;

			DMibExpectTrue(ConstructedWide == -(CSigned(1) << 90));
			DMibExpectTrue(AssignedWide == -(CSigned(1) << 90));
			DMibExpectTrue(ConstructedUnsignedWide == CUnsigned(1) << 90);
			DMibExpectTrue(AssignedUnsignedWide == CUnsigned(1) << 90);
#endif
		};
		DMibTestSuite("Literals")
		{
			DMibExpect(12_uint8, ==, uint8(12));
			DMibExpect(uint8(-12_uint8), ==, uint8(-12));
			DMibExpect(1234_uint16, ==, uint16(1234));
			DMibExpect(uint16(-1234_uint16), ==, uint16(-1234));
			DMibExpect(1234567890_uint32, ==, uint32(1234567890));
			DMibExpect(uint32(-1234567890_uint32), ==, uint32(-1234567890));
			DMibExpect(1234567890000_uint64, ==, uint64(constant_uint64(1234567890000)));
			DMibExpect(uint64(-1234567890000_uint64), ==, uint64(constant_uint64(-1234567890000)));

			DMibExpect(12_int8, ==, int8(12));
			DMibExpect(-12_int8, ==, int8(-12));
			DMibExpect(1234_int16, ==, int16(1234));
			DMibExpect(-1234_int16, ==, int16(-1234));
			DMibExpect(1234567890_int32, ==, int32(1234567890));
			DMibExpect(-1234567890_int32, ==, int32(-1234567890));
			DMibExpect(1234567890000_int64, ==, int64(constant_int64(1234567890000)));
			DMibExpect(-1234567890000_int64, ==, int64(constant_int64(-1234567890000)));

			DMibExpect(127_int8, ==, int8(127));
			DMibExpect(-127_int8, ==, int8(-127));
			DMibExpect(128_int8, ==, int8(128));
			DMibExpect(int8(-128_int8), ==, int8(-int8(128)));

			DMibExpect(32767_int16, ==, int16(32767));
			DMibExpect(-32767_int16, ==, int16(-32767));
			DMibExpect(32768_int16, ==, int16(32768));
			DMibExpect(int16(-32768_int16), ==, int16(-int16(32768)));

			DMibExpect(2147483647_int32, ==, int32(2147483647));
			DMibExpect(-2147483647_int32, ==, int32(-2147483647));
			DMibExpect(2147483648_int32, ==, int32(2147483648));
			[] DMibSuppressUndefinedSanitizer
			{
				DMibExpect(-2147483648_int32, ==, int32(-2147483648));
			}
			();

			DMibExpect(0xff_uint8, ==, uint8(0xff));
			DMibExpect(0xffff_uint16, ==, uint16(0xffff));
			DMibExpect(0xffffffff_uint32, ==, uint32(0xffffffff));
			DMibExpect(0xffffffffffffffff_uint64, ==, uint64(constant_uint64(0xffffffffffffffff)));
		};
		DMibTestCategoryFlags("Shift Left", ETestCategoryFlag_DisableValues | ETestCategoryFlag_Tests)
		{
			this->f_TestAll<TCShiftLeft>();
		};
		DMibTestCategoryFlags("Shift Right", ETestCategoryFlag_DisableValues | ETestCategoryFlag_Tests)
		{
			this->f_TestAll<TCShiftRight>();
		};
		{
			[[maybe_unused]] int32 Test = 0xffffffff;
			[[maybe_unused]] uint32 Testu = 0xffffffff;
			[[maybe_unused]] int32 Test2 = 0xffffffff;
			[[maybe_unused]] uint32 Testu2 = 0xffffffff;

			Test >>= 2;
			Testu >>= 2;
			Test2 <<= 2;
			Testu2 <<= 2;
			Testu2 += 0;
		}
		{
			TCInt<int16, uint16> Test = 0xffffffff;
			TCInt<uint16, uint16> Testu = 0xffffffff;
			TCInt<int16, uint16> Test2 = 0xffffffff;
			TCInt<uint16, uint16> Testu2 = 0xffffffff;

			Test >>= 2;
			Testu >>= 2;
			Test2 <<= 2;
			Testu2 <<= 2;
			Testu2 += 0;
		}

		{
			int80 Test = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", int80(-1));
			uint80 Testu = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", uint80(-1));
			int80 Test2 = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", int80(-1));
			uint80 Testu2 = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", uint80(-1));

			Test >>= 76;
			Testu >>= 76;
			Test2 <<= 76;
			Testu2 <<= 76;
			Testu2 += 0;
		}

		{
			int80 Test = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", int80(-1));
			uint80 Testu = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", uint80(-1));
			int80 Test2 = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", int80(-1));
			uint80 Testu2 = NMib::NStr::fg_StrToInt("0x923456789abcdefedcba", uint80(-1));

			Test >>= 76;
			Testu >>= 76;
			Test2 <<= 76;
			Testu2 <<= 76;
			Testu2 += 0;
		}

		{
			int80 Test = -1;
			uint80 Testu = -1;
			int80 Test2 = -1;
			uint80 Testu2 = -1;

			Test >>= 2;
			Testu >>= 2;
			Test2 <<= 2;
			Testu2 <<= 2;
			Testu2 += 0;
		}

		{
			int80 Test = -1;
			uint80 Testu = -1;
			int80 Test2 = -1;
			uint80 Testu2 = -1;

			Test >>= 2;
			Testu >>= 2;
			Test2 <<= 2;
			Testu2 <<= 2;
			Testu2 += 0;
		}

		DMibTestSuite("Addition")
		{
			this->f_TestAll<TCAddition>();
		};

		DMibTestSuite("Subtration")
		{
			this->f_TestAll<TCSubtration>();
		};

		DMibTestSuite("Limits")
		{
			static_assert(NMib::TCLimitsInt<uint32>::mc_Min == 0);
			static_assert(NMib::TCLimitsInt<uint32>::mc_Max == uint32(0xffffffff));
			static_assert(NMib::TCLimitsInt<int32>::mc_Min == int32(0x80000000));
			static_assert(NMib::TCLimitsInt<int32>::mc_Max == int32(0x7fffffff));
		};
	}

	DMibTestRegister(CInt_Tests, Malterlib::Numeric);
}
