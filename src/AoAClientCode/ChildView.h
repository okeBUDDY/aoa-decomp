// The view window that the MFC application wizard makes (0x40B100). The game
// never creates one: only its message map and OnPaint are left. The wizard's
// name.
#ifndef CHILDVIEW_H
#define CHILDVIEW_H

class CChildView : public CWnd {
 public:
  CChildView();
  virtual ~CChildView();

 protected:
  virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
  afx_msg void OnPaint();  // 0x40B100
  DECLARE_MESSAGE_MAP()
};

#endif
