#include "SCUI.h"

Tabel *tabel;
TextBox *textBox;
Button *button;
Tabel *tabel1;

void bc(){
	tabel1->text=textBox->text;
	RenewCell(tabel1);
}

int main(){
	Init("測試",640,360);

	tabel=CreateTabel(10,10,"輸入值：");
	textBox=CreateTextBox(80,10,100);
	button=CreateButton(10,50,"確定",bc);
	tabel1=CreateTabel(50,50,"");

	Loop();
	return 0;
}
