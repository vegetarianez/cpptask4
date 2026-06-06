

#include "pch.h"
#include "framework.h"
#include "cpptask4.h"
#include "cpptask4Dlg.h"
#include "afxdialogex.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include "GraphProcessor.h"
#include <stdexcept>
#include "Logger.h"



class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();


#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);


protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()





Ccpptask4Dlg::Ccpptask4Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_CPPTASK4_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void Ccpptask4Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT1, m_editLog);
}

BEGIN_MESSAGE_MAP(Ccpptask4Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON3, &Ccpptask4Dlg::OnBnClickedButton3)
END_MESSAGE_MAP()




BOOL Ccpptask4Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}


	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);


	return TRUE;
}

void Ccpptask4Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}


void Ccpptask4Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}


HCURSOR Ccpptask4Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void Ccpptask4Dlg::AppendLog(const CString& message) {
	SYSTEMTIME st;
	GetLocalTime(&st);

	CString logEntry;
	logEntry.Format(_T("[%02d:%02d:%02d] %s\r\n"),
		st.wHour, st.wMinute, st.wSecond, message);


	int length = m_editLog.GetWindowTextLength();
	m_editLog.SetSel(length, length);
	m_editLog.ReplaceSel(logEntry);
}

void Ccpptask4Dlg::OnBnClickedButton3()
{
	CFileDialog fileDlg(TRUE, _T("txt"), NULL, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY,
		_T("Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*||"));

	if (fileDlg.DoModal() != IDOK) {
		return;
	}

	CString strPath = fileDlg.GetPathName();
	CT2A ansiString(strPath);
	std::string filename(ansiString);

	try {
		AppendLog(_T("Запуск обработки файла..."));
		SetDlgItemText(IDC_STATIC, _T("Статус: Обработка..."));

		GraphProcessor processor;

		processor.LoadFromFile(filename);

		auto mst = processor.FindSpanningTree();

		processor.SaveToFile("output.txt", mst);

		AppendLog(_T("Успешно: остовное дерево сохранено в output.txt"));
		SetDlgItemText(IDC_STATIC, _T("Статус: Готово"));
		AfxMessageBox(_T("Обработка завершена успешно!"), MB_ICONINFORMATION);
	}
	catch (const std::runtime_error& e) {
		CString err;
		err.Format(_T("Ошибка данных: %S"), e.what());
		AppendLog(err);
		AfxMessageBox(err, MB_ICONWARNING);
		SetDlgItemText(IDC_STATIC, _T("Статус: Ошибка"));
	}
	catch (const std::exception& e) {
		CString err;
		err.Format(_T("Критическая ошибка: %S"), e.what());
		AppendLog(err);
		AfxMessageBox(err, MB_ICONERROR);
		SetDlgItemText(IDC_STATIC, _T("Статус: Сбой"));
	}
	catch (...) {
		AppendLog(_T("Произошла неизвестная ошибка."));
		AfxMessageBox(_T("Произошла критическая неизвестная ошибка!"), MB_ICONERROR);
	}
}