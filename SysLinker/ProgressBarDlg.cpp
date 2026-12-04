// ProgressBarDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "ProgressBarDlg.h"
#include "afxdialogex.h"
#include "resource.h"

// CProgressBarDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CProgressBarDlg, CDialogEx)

CProgressBarDlg::CProgressBarDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DIALOG_PROGRESS_BAR, pParent)
{
	
}

CProgressBarDlg::CProgressBarDlg(CString strMsg) : CDialogEx(IDD_DIALOG_PROGRESS_BAR, NULL)
{
	m_strMsg = strMsg;
}

CProgressBarDlg::~CProgressBarDlg()
{
}

void CProgressBarDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_PROGRESS1, m_ctrlProgressBar);
}


namespace
{
	constexpr UINT_PTR kCompletionTimer = 1;
	constexpr UINT kCompletionPollMs = 50;

	struct WorkerContext
	{
		AFX_THREADPROC worker;
		LPVOID parameter;
		HANDLE completionEvent;
	};

	UINT AFX_CDECL RunProgressWorker(LPVOID parameter)
	{
		const WorkerContext context = *static_cast<const WorkerContext*>(parameter);
		const UINT result = context.worker(context.parameter);

		// Signal after the worker returns, even if it finished before DoModal.
		::SetEvent(context.completionEvent);
		return result;
	}
}

BEGIN_MESSAGE_MAP(CProgressBarDlg, CDialogEx)
	ON_WM_TIMER()
	ON_WM_CLOSE()
END_MESSAGE_MAP()

BOOL CProgressBarDlg::RunWorker(AFX_THREADPROC worker, LPVOID parameter)
{
	m_completionEvent = ::CreateEvent(nullptr, TRUE, FALSE, nullptr);
	if (m_completionEvent == nullptr)
	{
		AfxMessageBox(_T("Could not create the worker completion event."));
		return FALSE;
	}

	WorkerContext context = { worker, parameter, m_completionEvent };
	if (AfxBeginThread(RunProgressWorker, &context) == nullptr)
	{
		::CloseHandle(m_completionEvent);
		m_completionEvent = nullptr;
		AfxMessageBox(_T("Could not start the worker thread."));
		return FALSE;
	}

	const INT_PTR dialogResult = DoModal();

	// If the window or timer could not start, keep the worker's parameters
	// alive until it finishes. The normal modal path already saw completion.
	const DWORD waitResult = dialogResult == IDOK
		? WAIT_OBJECT_0
		: ::WaitForSingleObject(m_completionEvent, INFINITE);
	::CloseHandle(m_completionEvent);
	m_completionEvent = nullptr;
	return waitResult == WAIT_OBJECT_0;
}

void CProgressBarDlg::OnTimer(UINT_PTR timerId)
{
	if (m_completionEvent == nullptr || timerId != kCompletionTimer)
	{
		CDialogEx::OnTimer(timerId);
		return;
	}

	if (::WaitForSingleObject(m_completionEvent, 0) == WAIT_OBJECT_0)
	{
		KillTimer(kCompletionTimer);
		EndDialog(IDOK);
	}
}

// Keep the modal window open until its worker has released the caller's data.
void CProgressBarDlg::OnClose()
{
	if (m_completionEvent == nullptr)
		CDialogEx::OnClose();
}

void CProgressBarDlg::OnCancel()
{
	if (m_completionEvent == nullptr)
		CDialogEx::OnCancel();
}

void CProgressBarDlg::OnOK()
{
	if (m_completionEvent == nullptr)
		CDialogEx::OnOK();
}


// CProgressBarDlg 메시지 처리기입니다.


BOOL CProgressBarDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CStatic* pStatic = (CStatic*)GetDlgItem(IDC_STATIC_MESSAGE);
	pStatic->SetWindowTextW(m_strMsg);
	m_ctrlProgressBar.SetMarquee(TRUE, 10);

	// Only RunWorker uses polling. The UI thread owns EndDialog.
	if (m_completionEvent != nullptr && SetTimer(kCompletionTimer, kCompletionPollMs, nullptr) == 0)
	{
		EndDialog(-1);
		return TRUE;
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


BOOL CProgressBarDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_RETURN) {
			return TRUE;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}
