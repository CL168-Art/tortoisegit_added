#include "stdafx.h"
#include "DiffViewExporter.h"

bool CaptureFullPaneStitched(CWnd* pPane, CLeftView* left, CBitmap& outBitmap)
{
	if (!pPane || !::IsWindow(pPane->GetSafeHwnd()) || !left)
		return false;
	CLeftView* pLeft = left;
	SCROLLINFO si = { sizeof(SCROLLINFO), SIF_RANGE | SIF_PAGE | SIF_POS | SIF_TRACKPOS };
	if ((pLeft->GetScrollInfo(SB_VERT, &si) != TRUE) || (si.nMax == 0))
		return false;
	CRect rClient;
	pPane->GetClientRect(&rClient);
	const int nPaneWidth = rClient.Width();
	const int nPaneHeight = rClient.Height();
	int nNewPos = 0;
	int nScreenLines = pLeft->GetScreenLines() - 1;
	int nLineHeight = 15;
	int nHeaderHeight = 27;
	int nFullHeight = nHeaderHeight + (si.nMax * nLineHeight);
	CDC* pWndDC = pPane->GetDC();
	CDC memDC;
	memDC.CreateCompatibleDC(pWndDC);
	CBitmap bOutputBitmap;
	bOutputBitmap.CreateCompatibleBitmap(pWndDC, nPaneWidth, nFullHeight);
	HGDIOBJ oldBmp = memDC.SelectObject(bOutputBitmap);
	int nYOffset = 0;
	int RemainingLines = si.nMax;
	for (; RemainingLines > 0; nNewPos += nScreenLines, RemainingLines -= nScreenLines)
	{
		pLeft->ScrollAllToLine(nNewPos);
		CDC tempMemDC;
		tempMemDC.CreateCompatibleDC(pWndDC);
		CBitmap tempOuputBitmap;
		tempOuputBitmap.CreateCompatibleBitmap(pWndDC, nPaneWidth, nPaneHeight);
		HGDIOBJ pOldTempBmp = tempMemDC.SelectObject(tempOuputBitmap);
		::PrintWindow(pPane->GetSafeHwnd(), tempMemDC, PW_RENDERFULLCONTENT);
		int LinesHeight = min(RemainingLines, nScreenLines) * nLineHeight;
		if (nNewPos == 0)
		{
			memDC.BitBlt(0, nYOffset, nPaneWidth, LinesHeight + nHeaderHeight, &tempMemDC, 0, 0, SRCCOPY);
			nYOffset += nHeaderHeight;
		}
		else
			memDC.BitBlt(0, nYOffset, nPaneWidth, LinesHeight, &tempMemDC, 0, nHeaderHeight, SRCCOPY); 
		nYOffset += LinesHeight;
		tempMemDC.SelectObject(pOldTempBmp);
		tempOuputBitmap.DeleteObject();
		tempMemDC.DeleteDC();
		::Sleep(10);
	}
	memDC.SelectObject(oldBmp);
	memDC.DeleteDC();
	pPane->ReleaseDC(pWndDC);
	outBitmap.Attach((HBITMAP)bOutputBitmap.Detach());
	return true;
}

bool ExportPNG(CSplitterWnd* splitter, CLeftView* left, const wchar_t* outputFileName)
{
	if (!splitter || !left || !outputFileName)
		return false;
	bool result = false;
	CBitmap bmpResult;
	CaptureFullPaneStitched(splitter, left, bmpResult);
	if (bmpResult.GetSafeHandle() != nullptr)
	{
		CImage image;
		image.Attach((HBITMAP)bmpResult.Detach());
		result = SUCCEEDED(image.Save(outputFileName, Gdiplus::ImageFormatPNG));
		HBITMAP hDetached = image.Detach();
		if (hDetached != NULL)
			::DeleteObject(hDetached);
	}
	return result;
}
