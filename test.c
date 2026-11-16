#include "SCUI.h"

Label *tabel;
TextBox *textBox;
Button *button;
Label *label1;

void bc(){
	label1->text=textBox->text;
	RenewCell(label1);
}

int main(){
	Init("測試",640,360);

	tabel=CreateLabel(10,10,"輸入值：");
	textBox=CreateTextBox(80,10,100);
	button=CreateButton(10,50,"確定",bc);
	label1=CreateLabel(50,50,"");

	Loop();
	return 0;
}
