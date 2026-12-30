#include "SCUI.h"

Label *tabel;
TextBox *textBox;
Button *button;
Label *label1;

void bc(){
	label1->text=textBox->text;
	RenewCell(label1);
	tabel->show=!tabel->show;
	RenewCell(tabel);
}

int main(){
	Init("測試",640,360);

	tabel=NewLabel(10,10,"輸入值：");
	textBox=NewTextBox(80,10,100);
	button=NewButton(10,50,"確定",bc);
	label1=NewLabel(50,50,"");

	Loop();
	return 0;
}
