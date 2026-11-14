#include<stdio.h>
#include "SCUI.h"

Button *b;
Tabel *t;
TextBox *inb;

void bc(){
	b->text="fuck";
	RenewCell(b);
}

int main(){
	Init("window",640,360);

	b=CreateButton(10,10,"hello",bc);
	t=CreateTabel(10,50,"fuck\nabc");
	inb=CreateTextBox(10,100,100);

	Loop();
	return 0;
}
