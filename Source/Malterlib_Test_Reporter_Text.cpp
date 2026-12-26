// Copyright © Unbroken AB
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <Mib/Test/Test>

#include "Malterlib_Test_Reporter_Text.h"

namespace NMib::NTest
{
	CTextTestResultsBrief::CTextTestResultsBrief(NCommandLine::EAnsiEncodingFlag _AnsiEncodingFlags)
		: CTextTestResults(_AnsiEncodingFlags)
	{
	}

	void CTextTestResultsBrief::fp_AddReport
		(
			NStr::CStr const &_FileLocation
			, NStr::CStr const &_Result
			, NStr::CStr const &_TestPath
			, NStr::CStr const &_Expression
			, NStr::CStr const &_Values
			, ETestSeverity _Severity
			, bool _bHeader
		)
	{
		using namespace NStr;
		NStr::CStr Result = _Result;
		if (Result == "FAILED (Expected) and ABORTED")
			Result = "FAILED (Exp) and AB";

		if (_bHeader)
		{
			fp_ReportText
				(
					"{} {} {}  [{}]{\n}"_f
					<< fp_ColorHeading("{sj100,a-}"_f << _TestPath)
					<< fp_ColorHeading("{sj20,a-}"_f << Result)
					<< fp_ColorHeading(_Expression)
					<< fp_ColorHeading(_Values)
					, _Severity
				)
			;
		}
		else
		{
			fp_ReportText
				(
					"{} {} {}  [{}]{\n}"_f
					<< fp_ColorPath("{sj100,a-}"_f << _TestPath)
					<< fp_ColorSeverity("{sj20,a-}"_f << Result, _Severity)
					<< fp_ColorExpression(_Expression)
					<< fp_ColorValues(_Values)
					, _Severity
				)
			;
		}
	}

	CTextTestResults::CTextTestResults(NCommandLine::EAnsiEncodingFlag _AnsiEncodingFlags)
		: mp_AnsiEncodingFlags(_AnsiEncodingFlags)
	{
	}

	ETestReportFlag CTextTestResults::f_GetReportFlags()
	{
		return mp_ReportFlags;
	}

	NStr::CStr CTextTestResults::fp_ColorPath(NStr::CStr const &_String) const
	{
		using namespace NStr;
		NCommandLine::CAnsiEncoding AnsiEncoding(mp_AnsiEncodingFlags);
		return "{}{}{}"_f << AnsiEncoding.f_ForegroundRGBFormat(220, 220, 220) << _String << AnsiEncoding.f_Default();
	}

	static NStr::CStr fg_FormatOperators(NCommandLine::CAnsiEncoding const &_AnsiEncoding, NStr::CStr const &_String, NStr::CStr const &_DefaultFormat)
	{
		using namespace NStr;
		auto fColorExpr = [&](CStr const &_String)
			{
				return CStr("{}{}{}"_f << _AnsiEncoding.f_ForegroundRGBFormat(255, 255, 255) << _String << _DefaultFormat);
			}
		;

		CStr String = _String;
		String = String.f_Replace("[", fColorExpr("["));
		String = String.f_Replace("=", fColorExpr("="));
		String = String.f_Replace("]", fColorExpr("]"));
		String = String.f_Replace("!", fColorExpr("!"));
		String = String.f_Replace("<", fColorExpr("<"));
		String = String.f_Replace(">", fColorExpr(">"));
		String = String.f_Replace("{", fColorExpr("{"));
		String = String.f_Replace("}", fColorExpr("}"));
		String = String.f_Replace("^", fColorExpr("^"));
		String = String.f_Replace("~", fColorExpr("~"));
		String = String.f_Replace("&", fColorExpr("&"));
		String = String.f_Replace("|", fColorExpr("|"));
		String = String.f_Replace("(", fColorExpr("("));
		String = String.f_Replace(")", fColorExpr(")"));
		String = String.f_Replace("+", fColorExpr("+"));
		String = String.f_Replace("-", fColorExpr("-"));
		String = String.f_Replace("/", fColorExpr("/"));
		String = String.f_Replace("*", fColorExpr("*"));
		String = String.f_Replace(",", fColorExpr(","));

		return String;
	}

	NStr::CStr CTextTestResults::fp_ColorExpression(NStr::CStr const &_String) const
	{
		using namespace NStr;
		NCommandLine::CAnsiEncoding AnsiEncoding(mp_AnsiEncodingFlags);
		CStr Color = AnsiEncoding.f_ForegroundRGBFormat(0xFF, 0xD7, 0x00);
		CStr String = fg_FormatOperators(AnsiEncoding, _String, Color);
		return "{}{}{}"_f << Color << String << AnsiEncoding.f_Default();
	}

	NStr::CStr CTextTestResults::fp_ColorValues(NStr::CStr const &_String) const
	{
		using namespace NStr;
		NCommandLine::CAnsiEncoding AnsiEncoding(mp_AnsiEncodingFlags);
		CStr Color = AnsiEncoding.f_ForegroundRGBFormat(0xFF, 0x8A, 0xC5);
		CStr String = fg_FormatOperators(AnsiEncoding, _String, Color);
		return "{}{}{}"_f << Color << String << AnsiEncoding.f_Default();
	}

	NStr::CStr CTextTestResults::fp_ColorFileLocation(NStr::CStr const &_String) const
	{
		using namespace NStr;
		NCommandLine::CAnsiEncoding AnsiEncoding(mp_AnsiEncodingFlags);
		return "{}{}{}"_f << AnsiEncoding.f_ForegroundRGBFormat(160, 160, 160) << _String << AnsiEncoding.f_Default();
	}

	NStr::CStr CTextTestResults::fp_ColorHeading(NStr::CStr const &_String) const
	{
		using namespace NStr;
		NCommandLine::CAnsiEncoding AnsiEncoding(mp_AnsiEncodingFlags);
		return "{}{}{}"_f << AnsiEncoding.f_Bold() << _String << AnsiEncoding.f_Default();
	}

	NStr::CStr CTextTestResults::fp_ColorSeverity(NStr::CStr const &_ToColor, ETestSeverity _Severity) const
	{
		NCommandLine::CAnsiEncoding AnsiEncoding(mp_AnsiEncodingFlags);
		switch (_Severity)
		{
		case ETestSeverity_Error: return AnsiEncoding.f_StatusError(_ToColor);
		case ETestSeverity_Warning: return AnsiEncoding.f_StatusWarning(_ToColor);
		case ETestSeverity_Success: return AnsiEncoding.f_StatusNormal(_ToColor);
		default: return _ToColor;
		}
	}

	void CTextTestResults::fp_AddReport
		(
			NStr::CStr const &_FileLocation
			, NStr::CStr const &_Result
			, NStr::CStr const &_TestPath
			, NStr::CStr const &_Expression
			, NStr::CStr const &_Values
			, ETestSeverity _Severity
			, bool _bHeader
		)
	{
		using namespace NStr;
		if (_bHeader)
			fp_ReportText("{} {} {}{\n}"_f << fp_ColorHeading("{sl100,a-}"_f << _FileLocation) << fp_ColorHeading("{sl24,a-}"_f << _Result) << fp_ColorHeading(_TestPath), _Severity);
		else
		{
			CStr Values;
			if (_Values)
				Values = "{\n}{}{\n}{\n}"_f << fp_ColorValues("{}"_f << _Values.f_Indent("    ", true));

			fp_ReportText
				(
					"{} {} {}{\n}{\n}{}{\n}{}"_f
					<< fp_ColorFileLocation("{sl100,a-}"_f << _FileLocation)
					<< fp_ColorSeverity("{sl24,a-}"_f << _Result, _Severity)
					<< fp_ColorPath(_TestPath)
					<< fp_ColorExpression("{}"_f << _Expression.f_Indent("    ", true))
					<< Values
					, _Severity
				)
			;
		}
	}

	void CTextTestResults::f_ReportHeader(ETestReportFlag _ReportFlags)
	{
		mp_ReportFlags = _ReportFlags;
		fp_ReportText("------ Tests started ------" DMibNewLine, ETestSeverity_None);
		fp_AddReport("", "Result", "Test Path", "Expression", "Values", ETestSeverity_None, true);
	}

	void CTextTestResults::f_ReportFooter(umint _nTestsTotal, umint _nSuccessful, umint _nSuccessUnexpected, umint _nFailed, umint _nExpectFailed, umint _nWarnings, umint _nIgnored)
	{
		using namespace NStr;
		fp_ReportText
			(
				NStr::CStr::CFormat(DMibNewLine "========== Test: {} ({}) succeeded (unexpected), {} ({}) failed (expected), {} warnings, {} ignored ==========" DMibNewLine DMibNewLine)
				<< fp_ColorSeverity("{}"_f << _nSuccessful, _nSuccessful > 0 ? ETestSeverity_Success : ETestSeverity_None)
				<< fp_ColorSeverity("{}"_f << _nSuccessUnexpected, _nSuccessUnexpected > 0 ? ETestSeverity_Warning : ETestSeverity_None)
				<< fp_ColorSeverity("{}"_f << _nFailed, _nFailed > 0 ? ETestSeverity_Error : ETestSeverity_None)
				<< fp_ColorSeverity("{}"_f << _nExpectFailed, _nExpectFailed > 0 ? ETestSeverity_Warning : ETestSeverity_None)
				<< fp_ColorSeverity("{}"_f << _nWarnings, _nWarnings > 0 ? ETestSeverity_Warning : ETestSeverity_None)
				<< _nIgnored
				, ETestSeverity_None
			)
		;
	}

	ETestNeedReportFlag CTextTestResults::f_NeedReport(ETestResult _Result, ETest _FailureAction, ECheckType _CheckType, ETestFlag _Flags)
	{
		bool bReport = false;
		if (_Result == ETestResult_Fail)
		{
			switch (_FailureAction)
			{
			case ETest_Warn:
				if (mp_ReportFlags & ETestReportFlag_Warning)
					bReport = true;
				break;
			case ETest_Fail:
				if (mp_ReportFlags & ETestReportFlag_Fail)
					bReport = true;
				if (mp_ReportFlags & ETestReportFlag_BreakOnFail)
					DMibPDebugBreak;
				break;
			case ETest_ExpectFail:
				if (mp_ReportFlags & ETestReportFlag_ExpectFail)
					bReport = true;
				break;
			case ETest_FailAndStop:
				if (mp_ReportFlags & ETestReportFlag_FailAndStop)
					bReport = true;
				if (mp_ReportFlags & ETestReportFlag_BreakOnFail)
					DMibPDebugBreak;
				break;
			case ETest_ExpectFailAndStop:
				if (mp_ReportFlags & ETestReportFlag_ExpectFailAndStop)
					bReport = true;
				break;
			case ETest_None: break;
			}
		}
		else if (_Result == ETestResult_Success)
		{
			if (_FailureAction == ETest_ExpectFail || _FailureAction == ETest_ExpectFailAndStop)
				bReport = true;
			else if (mp_ReportFlags & ETestReportFlag_Success)
				bReport = true;
		}
		else if (_Result == ETestResult_Ignored)
		{
			if (mp_ReportFlags & ETestReportFlag_Ignored)
				bReport = true;
		}
		if (bReport)
			return ETestNeedReportFlag_Count | ETestNeedReportFlag_Report;
		else
			return ETestNeedReportFlag_Count;
	}

	void CTextTestResults::f_ReportResult
		(
			ETestResult _Result
			, NStr::CStr const &_TestPath
			, NStr::CStr const &_Message
			, NStr::CStr const &_Values
			, CTestLocation const &_Location
			, ETest _FailureAction
			, ECheckType _CheckType
			, ETestFlag _Flags
			, NStr::CStr const &_ExtraMultiLineReportData
		)
	{
		auto fReport = [&, this](NStr::CStr const &_MessageStr, ETestSeverity _Severity)
			{
				NStr::CStr FileLocation = NStr::CStr::CFormat(DMibPFileLineFormat "") << _Location.m_File << _Location.m_Line;
				fp_AddReport(FileLocation, _MessageStr, _TestPath, _Message, _Values, _Severity, false);
				if (!_ExtraMultiLineReportData.f_IsEmpty())
				{
					fp_ReportText("	" DMibNewLine, ETestSeverity_None);

					bool bLastEmpty = false;
					for (auto &Line : _ExtraMultiLineReportData.f_SplitLine())
					{
						bLastEmpty = Line.f_IsEmpty();
						fp_ReportText(NStr::CStr::CFormat("	{}" DMibNewLine) << Line, ETestSeverity_None);
					}

					if (!bLastEmpty)
						fp_ReportText("	" DMibNewLine, ETestSeverity_None);
				}
			}
		;
		if (_Result == ETestResult_Fail)
		{
			switch (_FailureAction)
			{
			case ETest_Warn:
				if (mp_ReportFlags & ETestReportFlag_Warning)
					fReport("Warning", ETestSeverity_Warning);
				break;
			case ETest_Fail:
				if (mp_ReportFlags & ETestReportFlag_Fail)
					fReport("FAILED", ETestSeverity_Error);
				break;
			case ETest_ExpectFail:
				if (mp_ReportFlags & ETestReportFlag_ExpectFail)
					fReport("FAILED (Expected)", ETestSeverity_Warning);
				break;
			case ETest_FailAndStop:
				if (mp_ReportFlags & ETestReportFlag_FailAndStop)
					fReport("FAILED and ABORTED", ETestSeverity_Error);
				break;
			case ETest_ExpectFailAndStop:
				if (mp_ReportFlags & ETestReportFlag_ExpectFailAndStop)
					fReport("FAILED (Expected) and ABORTED", ETestSeverity_Warning);
				break;
			case ETest_None: break;
			}
		}
		else if (_Result == ETestResult_Success)
		{
			switch (_FailureAction)
			{
			case ETest_ExpectFail:
			case ETest_ExpectFailAndStop:
				if (mp_ReportFlags & ETestReportFlag_Fail)
					fReport("Success (UNEXPECTED)", ETestSeverity_Warning);
				break;
			default:
				if (mp_ReportFlags & ETestReportFlag_Success)
					fReport("Success", ETestSeverity_Success);
				break;
			}
		}
		else if (_Result == ETestResult_Ignored)
		{
			if (mp_ReportFlags & ETestReportFlag_Ignored)
				fReport("Ignored", ETestSeverity_None);
		}
	}

	void CTextTestResults::f_ReportSuite(NStr::CStr const &_TestPath, NContainer::TCSet<NStr::CStr> const &_TestGroups, CTestLocation const &_Location)
	{
	}

	void CTextTestResults::f_PerformanceResults(CTestPerformanceResults const &_Results)
	{
		if (!(mp_ReportFlags & (ETestReportFlag_DetailedPerformance | ETestReportFlag_DetailedMemory)))
			return;

		CTestPerformanceResults Results = _Results;
		CTestPerformanceResult const *pBaseLine = nullptr;
		umint nResults = Results.m_Results.f_GetLen();
		NContainer::TCSet<NStr::CStr> Counters;

		Results.m_Results.f_Sort
			(
				[](CTestPerformanceResult const &_Left, CTestPerformanceResult const &_Right) -> COrdering_Partial
				{
					if (auto Result = (_Left.m_MeasureType == ETestMeasureType_Baseline) <=> (_Right.m_MeasureType == ETestMeasureType_Baseline); Result != 0)
						return Result;

					if (auto Result = (_Left.m_MeasureType == ETestMeasureType_Debug) <=> (_Right.m_MeasureType == ETestMeasureType_Debug); Result != 0)
						return Result;

					return _Left.m_Time.m_Min <=> _Right.m_Time.m_Min;
				}
			)
		;

		for (auto const &Result : Results.m_Results)
		{
			if (!pBaseLine && Result.m_MeasureType == ETestMeasureType_Baseline)
				pBaseLine = &Result;

			for (auto iCounter = Result.m_PerformanceCounters.f_GetIterator(); iCounter; ++iCounter)
				Counters[iCounter.f_GetKey()];
		}

		if (mp_ReportFlags & ETestReportFlag_DetailedPerformance)
		{
			auto fReportRow0 = [&]
				(
					NStr::CStr const &_Name
					, NStr::CStr const &_Iterations
					, NStr::CStr const &_IterationsPerSec
					, NStr::CStr const &_ThroughputPerSec
					, NStr::CStr const &_BaseLine
					, NStr::CStr const &_Repetitions
					, NStr::CStr const &_CyclesMedian
					, NStr::CStr const &_CyclesAverage
					, NStr::CStr const &_CyclesMin
					, NStr::CStr const &_CyclesMax
					, NStr::CStr const &_CyclesStdDev
				)
				{
					fp_ReportText
						(
							NStr::CStr::CFormat("{sz20,a-}{sz17}{sz17}{sz17}{sz12}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}" DMibNewLine)
							<< _Name
							<< _Iterations
							<< _IterationsPerSec
							<< _ThroughputPerSec
							<< _BaseLine
							<< _Repetitions
							<< _CyclesMin
							<< _CyclesMedian
							<< _CyclesAverage
							<< _CyclesMax
							<< _CyclesStdDev
							, ETestSeverity_None
						)
					;
				}
			;

			auto fReportRow1 = [&]
				(
					NStr::CStr const &_Name
					, NStr::CStr const &_TimeMedian
					, NStr::CStr const &_TimeAverage
					, NStr::CStr const &_TimeMin
					, NStr::CStr const &_TimeMax
					, NStr::CStr const &_TimeStdDev
				)
				{
					fp_ReportText
						(
							NStr::CStr::CFormat("{sz20,a-}{sz16}{sz16}{sz16}{sz16}{sz16}" DMibNewLine) << _Name << _TimeMin << _TimeMedian << _TimeAverage << _TimeMax << _TimeStdDev
							, ETestSeverity_None
						)
					;
				}
			;

			fReportRow0
				(
					"Name(*=ref)"
					, "Iterations"
					, "Iteratians/s"
					, "Throughput/s"
					, "Baseline(%)"
					, "Repetitions"
					, "Median(cycles)"
					, "Average(cycles)"
					, "Min(cycles)"
					, "Max(cycles)"
					, "StdDev(%)"
				)
			;

			for (umint iResult = 0; iResult < nResults; ++iResult)
			{
				CTestPerformanceResult const &Result = Results.m_Results[iResult];
				NStr::CStr Name = Result.m_Name;
				if (Result.m_MeasureType == ETestMeasureType_Reference)
					Name = "*" + Name;
				else if (Result.m_MeasureType == ETestMeasureType_Baseline)
					Name = "+" + Name;
				else if (Result.m_MeasureType == ETestMeasureType_Debug)
					Name = "-" + Name;
				else
					Name = " " + Name;

				NStr::CStr BaseLine;
				auto IterationsPerSec = (fp64(1.0) / Result.m_Time.m_Min);
				auto Throughput = (fp64(Result.m_nContributingThreads) / Result.m_Time.m_Min);
				if (pBaseLine && (&Result != pBaseLine))
					BaseLine = NStr::CStr::CFormat("{fe2,fn2}") << (pBaseLine->m_Cycles.m_Min / Result.m_Cycles.m_Min) * 100.0;
				if (pBaseLine && (mp_ReportFlags & ETestReportFlag_CompareToBaseline) && pBaseLine != &Result)
				{
					fReportRow0
						(
							Name
							, NStr::CStr::CFormat("{}") << Result.m_nIterations
							, NStr::CStr::CFormat("{}.{fr1,fn1}") << IterationsPerSec.f_ToInt() << IterationsPerSec.f_Fraction()
							, NStr::CStr::CFormat("{}.{fr1,fn1}") << Throughput.f_ToInt() << Throughput.f_Fraction()
							, BaseLine
							, NStr::CStr::CFormat("{}") << Result.m_nRepetitions
							, NStr::CStr::CFormat("+ {fe2,fn2}") << (Result.m_Cycles.m_Median - pBaseLine->m_Cycles.m_Median)
							, NStr::CStr::CFormat("+ {fe2,fn2}") << (Result.m_Cycles.m_Average - pBaseLine->m_Cycles.m_Average)
							, NStr::CStr::CFormat("+ {fe2,fn2}") << (Result.m_Cycles.m_Min - pBaseLine->m_Cycles.m_Min)
							, NStr::CStr::CFormat("+ {fe2,fn2}") << (Result.m_Cycles.m_Max - pBaseLine->m_Cycles.m_Max)
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Cycles.f_StdDevFraction() * 100.0
						)
					;
				}
				else
				{
					fReportRow0
						(
							Name
							, NStr::CStr::CFormat("{}") << Result.m_nIterations
							, NStr::CStr::CFormat("{}.{fr1,fn1}") << IterationsPerSec.f_ToInt() << IterationsPerSec.f_Fraction()
							, NStr::CStr::CFormat("{}.{fr1,fn1}") << Throughput.f_ToInt() << Throughput.f_Fraction()
							, BaseLine
							, NStr::CStr::CFormat("{}") << Result.m_nRepetitions
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Cycles.m_Median
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Cycles.m_Average
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Cycles.m_Min
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Cycles.m_Max
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Cycles.f_StdDevFraction() * 100.0
						)
					;
				}
			}

			fp64 SmallestAverage = fp64::fs_Inf();
			for (umint iResult = 0; iResult < nResults; ++iResult)
			{
				CTestPerformanceResult const &Result = Results.m_Results[iResult];
				if (Result.m_MeasureType == ETestMeasureType_Baseline && nResults != 1)
					continue; // Baseline is normally much smaller
				if (Result.m_Time.m_Min < SmallestAverage)
					SmallestAverage = Result.m_Time.m_Min;
			}

			NStr::CStr TimeUnit;
			fp64 TimeScale;

			if (SmallestAverage < 0.000000000001)
			{
				TimeUnit = "fs";
				TimeScale = 1000000000000000.0;
			}
			else if (SmallestAverage < 0.000000001)
			{
				TimeUnit = "ps";
				TimeScale = 1000000000000.0;
			}
			else if (SmallestAverage < 0.000001)
			{
				TimeUnit = "ns";
				TimeScale = 1000000000.0;
			}
			else if (SmallestAverage < 0.001)
			{
				TimeUnit = NStr::CStr(str_utf8("µs"));
				TimeScale = 1000000.0;
			}
			else if (SmallestAverage < 1.0)
			{
				TimeUnit = "ms";
				TimeScale = 1000.0;
			}
			else
			{
				TimeUnit = "s";
				TimeScale = 1.0;
			}

			fReportRow1
				(
					"Name(*=ref)"
					, NStr::CStr::CFormat("Median({})") << TimeUnit
					, NStr::CStr::CFormat("Average({})") << TimeUnit
					, NStr::CStr::CFormat("Min({})") << TimeUnit
					, NStr::CStr::CFormat("Max({})") << TimeUnit
					, "StdDev(%)"
				)
			;
			for (umint iResult = 0; iResult < nResults; ++iResult)
			{
				CTestPerformanceResult const &Result = Results.m_Results[iResult];
				NStr::CStr Name = Result.m_Name;
				if (Result.m_MeasureType == ETestMeasureType_Reference)
					Name = "*" + Name;
				else if (Result.m_MeasureType == ETestMeasureType_Baseline)
					Name = "+" + Name;
				else if (Result.m_MeasureType == ETestMeasureType_Debug)
					Name = "-" + Name;
				else
					Name = " " + Name;

				if ((pBaseLine && pBaseLine != &Result && (mp_ReportFlags & ETestReportFlag_CompareToBaseline)))
				{
					fReportRow1
						(
							Name
							, NStr::CStr::CFormat("+ {fd3,fm3}") << (Result.m_Time.m_Median - pBaseLine->m_Time.m_Median) * TimeScale
							, NStr::CStr::CFormat("+ {fd3,fm3}") << (Result.m_Time.m_Average - pBaseLine->m_Time.m_Average) * TimeScale
							, NStr::CStr::CFormat("+ {fd3,fm3}") << (Result.m_Time.m_Min - pBaseLine->m_Time.m_Min) * TimeScale
							, NStr::CStr::CFormat("+ {fd3,fm3}") << (Result.m_Time.m_Max - pBaseLine->m_Time.m_Max) * TimeScale
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Time.f_StdDevFraction() * 100.0
						)
					;
				}
				else
				{
					fReportRow1
						(
							Name
							, NStr::CStr::CFormat("{fd3,fm3}") << Result.m_Time.m_Median * TimeScale
							, NStr::CStr::CFormat("{fd3,fm3}") << Result.m_Time.m_Average * TimeScale
							, NStr::CStr::CFormat("{fd3,fm3}") << Result.m_Time.m_Min * TimeScale
							, NStr::CStr::CFormat("{fd3,fm3}") << Result.m_Time.m_Max * TimeScale
							, NStr::CStr::CFormat("{fe2,fn2}") << Result.m_Time.f_StdDevFraction() * 100.0
						)
					;
				}
			}
		}

		if (!Counters.f_IsEmpty())
		{
			auto fReportCounterRow = [&]
				(
					NStr::CStr const &_Counter
					, NStr::CStr const &_Name
					, NStr::CStr const &_CyclesMedian
					, NStr::CStr const &_CyclesAverage
					, NStr::CStr const &_CyclesMin
					, NStr::CStr const &_CyclesMax
					, NStr::CStr const &_CyclesStdDev
				)
				{
					fp_ReportText
						(
							NStr::CStr::CFormat("{sz20,a-}{sz20,a-}{sz16}{sz16}{sz16}{sz16}{sz16}" DMibNewLine)
							<< _Counter
							<< _Name
							<< _CyclesMedian
							<< _CyclesAverage
							<< _CyclesMin
							<< _CyclesMax
							<< _CyclesStdDev
							, ETestSeverity_None
						)
					;
				}
			;

			for (auto iCounter = Counters.f_GetIterator(); iCounter; ++iCounter)
			{
				fReportCounterRow("Counter", "Name", "Median", "Average", "Min", "Max", "StdDev(%)");
				fp_ReportText(NStr::CStr::CFormat("{}" DMibNewLine) << *iCounter, ETestSeverity_None);
				for (auto iResult = Results.m_Results.f_GetIterator(); iResult; ++iResult)
				{
					CTestPerformanceResult const &Result = *iResult;

					CTestStats const *pStat = Result.m_PerformanceCounters.f_FindEqual(*iCounter);

					CTestStats const *pBaselineStat
						= (pBaseLine && (mp_ReportFlags & ETestReportFlag_CompareToBaseline) && pBaseLine != &Result) ? pBaseLine->m_PerformanceCounters.f_FindEqual(*iCounter) : nullptr
					;

					if (pStat)
					{
						NStr::CStr Name = Result.m_Name;
						if (Result.m_MeasureType == ETestMeasureType_Reference)
							Name = "*" + Name;
						else if (Result.m_MeasureType == ETestMeasureType_Baseline)
							Name = "+" + Name;
						else if (Result.m_MeasureType == ETestMeasureType_Debug)
							Name = "-" + Name;
						else
							Name = " " + Name;

						if (pBaselineStat)
						{
							fReportCounterRow
								(
									""
									, Name
									, NStr::CStr::CFormat("+ {fe2,fn2}") << (pStat->m_Median - pBaselineStat->m_Median)
									, NStr::CStr::CFormat("+ {fe2,fn2}") << (pStat->m_Average - pBaselineStat->m_Average)
									, NStr::CStr::CFormat("+ {fe2,fn2}") << (pStat->m_Min - pBaselineStat->m_Min)
									, NStr::CStr::CFormat("+ {fe2,fn2}") << (pStat->m_Max - pBaselineStat->m_Max)
									, NStr::CStr::CFormat("{fe2,fn2}") << pStat->f_StdDevFraction() * 100.0
								)
							;
						}
						else
						{
							fReportCounterRow
								(
									""
									, Name
									, NStr::CStr::CFormat("{fe2,fn2}") << pStat->m_Median
									, NStr::CStr::CFormat("{fe2,fn2}") << pStat->m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStat->m_Min
									, NStr::CStr::CFormat("{fe2,fn2}") << pStat->m_Max
									, NStr::CStr::CFormat("{fe2,fn2}") << pStat->f_StdDevFraction() * 100.0
								)
							;
						}
					}
				}
			}
		}
	}

	void CTextTestResults::f_MemoryResults(CTestMemoryResults const &_Results)
	{
		if (mp_ReportFlags & ETestReportFlag_DetailedMemory)
		{
			auto fReportRow = [&]
				(
					NStr::CStr const &_Allocator
					, NStr::CStr const &_Name
					, NStr::CStr const &_Iterations
					, NStr::CStr const &_Repetitions
					, NStr::CStr const &_BytesMaxAlloc
					, NStr::CStr const &_Allocations
					, NStr::CStr const &_Frees
					, NStr::CStr const &_Resizes
					, NStr::CStr const &_Reallocs
					, NStr::CStr const &_GetSizes
					, NStr::CStr const &_Protects
					, NStr::CStr const &_Commits
					, NStr::CStr const &_Decommits
					, NStr::CStr const &_BytesAlloc
					, NStr::CStr const &_BytesFree
					, NStr::CStr const &_BytesResize
					, NStr::CStr const &_BytesRealloc
					, NStr::CStr const &_BytesProtect
					, NStr::CStr const &_BytesCommit
					, NStr::CStr const &_BytesDecommit
					, NStr::CStr const &_BytesOverhead
					, NStr::CStr const &_BytesWaste
					, NStr::CStr const &_OverheadAtMax
					, NStr::CStr const &_WasteAtMax
					, NStr::CStr const &_AllocationsAtMax
				)
				{
					fp_ReportText
						(
							NStr::CStr::CFormat
							(
								"{sz20,a-}{sz20,a-}{sz12}{sz12}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}{sz16}"
								"" DMibNewLine
							)
							<< _Allocator
							<< _Name
							<< _Iterations
							<< _Repetitions
							<< _BytesMaxAlloc
							<< _Allocations
							<< _Frees
							<< _Resizes
							<< _Reallocs
							<< _GetSizes
							<< _Protects
							<< _Commits
							<< _Decommits
							<< _BytesAlloc
							<< _BytesFree
							<< _BytesResize
							<< _BytesRealloc
							<< _BytesProtect
							<< _BytesCommit
							<< _BytesDecommit
							<< _BytesOverhead
							<< _BytesWaste
							<< _OverheadAtMax
							<< _WasteAtMax
							<< _AllocationsAtMax
							, ETestSeverity_None
						)
					;
				}
			;

			fReportRow
				(
					"Allocator"
					, "Name(*=ref)"
					, "Iterations"
					, "Repetitions"
					, "BytesMaxAlloc"
					, "nAllocations"
					, "nFree"
					, "nResize"
					, "nRealloc"
					, "nGetSize"
					, "nProtect"
					, "nCommit"
					, "nDecommit"
					, "BytesAlloc"
					, "BytesFree"
					, "BytesResize"
					, "BytesRealloc"
					, "BytesProtect"
					, "BytesCommit"
					, "BytesDecommit"
					, "BytesOverhead"
					, "BytesWaste"
					, "OverheadAtMax"
					, "WasteAtMax"
					, "nAllocAtMax"
				)
			;

			NContainer::TCSet<NStr::CStr> Allocators;
			Allocators["All"];
			umint nResults = _Results.m_Results.f_GetLen();
			for (umint iResult = 0; iResult < nResults; ++iResult)
			{
				CTestMemoryResult const &Result = _Results.m_Results[iResult];

				NMisc::fg_ForEach
					(
						Result.m_PerAllocationType
						, [&](CTestMemoryStats const &_Stats)
						{
							Allocators[Result.m_PerAllocationType.fs_GetKey(_Stats)];
						}
					)
				;
			}

			CTestMemoryStats EmptyStats;

			NMisc::fg_ForEach
				(
					Allocators
					, [&](NStr::CStr const &_Allocator)
					{
						fp_ReportText(NStr::CStr::CFormat("{}" DMibNewLine) << _Allocator, ETestSeverity_None);
						umint nResults = _Results.m_Results.f_GetLen();
						for (umint iResult = 0; iResult < nResults; ++iResult)
						{
							CTestMemoryResult const &Result = _Results.m_Results[iResult];
							NStr::CStr Name = Result.m_Name;
							if (Result.m_MeasureType == ETestMeasureType_Reference)
								Name = "*" + Name;
							else if (Result.m_MeasureType == ETestMeasureType_Baseline)
								Name = "+" + Name;
							else if (Result.m_MeasureType == ETestMeasureType_Debug)
								Name = "-" + Name;
							else
								Name = " " + Name;

							CTestMemoryStats const *pStats = nullptr;
							if (_Allocator == "All")
								pStats = &Result.m_AllAllocations;
							else
							{
								pStats = Result.m_PerAllocationType.f_FindEqual(_Allocator);
								if (!pStats)
									pStats = &EmptyStats;
							}

							fReportRow
								(
									""
									, Name
									, NStr::CStr::CFormat("{}") << Result.m_nIterations
									, NStr::CStr::CFormat("{}") << Result.m_nRepetitions
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesMaxAlloc.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nAllocations.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nFree.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nResize.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nRealloc.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nGetSize.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nProtect.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nCommit.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_nDecommit.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesAlloc.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesFree.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesResize.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesRealloc.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesProtect.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesCommit.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesDecommit.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesOverhead.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_BytesPotentialWaste.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_AtBytesMaxAlloc.m_BytesOverhead.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_AtBytesMaxAlloc.m_BytesPotentialWaste.m_Average
									, NStr::CStr::CFormat("{fe2,fn2}") << pStats->m_AtBytesMaxAlloc.m_nAllocations.m_Average
								)
							;
						}
					}
				)
			;
		}
	}
}
