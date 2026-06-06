
// cpptask4Dlg.h: файл заголовка
//

#pragma once


// Диалоговое окно Ccpptask4Dlg
class Ccpptask4Dlg : public CDialogEx
{
// Создание
public:
	Ccpptask4Dlg(CWnd* pParent = nullptr);	// стандартный конструктор

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CPPTASK4_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// поддержка DDX/DDV


// Реализация
protected:
	HICON m_hIcon;

	// Созданные функции схемы сообщений
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	void Ccpptask4Dlg::AppendLog(const CString& message);
	DECLARE_MESSAGE_MAP()
public:
	CEdit m_editLog;
	afx_msg void OnBnClickedButton3();
};
