/*
 * Copyright (C) 2026 cji-3
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * Or see <https://www.gnu.org/licenses/>.
 */

/**
 * 小駝峰為私有物件
 */

#include "SDL3/SDL.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "CLS/CLS.h"
#include "SCUI.h"
#include <stdio.h>
#include <stdbool.h>

static SDL_Window *window;
static SDL_Renderer *renderer;
static CLS_List *list;
static TTF_Font *font;
static TextBox *inputCell=NULL;
static SDL_TimerID timerId;

#define SDL_EVENT_SC SDL_EVENT_USER	//自訂事件

#define setFr(FR,X,Y,W,H) do{fr.x=X;fr.y=Y;fr.w=W;fr.h=H;}while(0)
#define cellToType(/* Cell* */CELL) ((Button*)CELL)->type
#define cellToShow(/* Cell* */SHOW) ((Button*)SHOW)->show

#define debug(...) printf(__VA_ARGS__)

void Init(const char *title,int w,int h){
	SDL_Init(SDL_INIT_VIDEO);
	window=SDL_CreateWindow(title,w,h,0);
	renderer=SDL_CreateRenderer(window,NULL);
	list=CLS_Create(sizeof(Button*));
	TTF_Init();
	//font=TTF_OpenFont("c:\\windows\\fonts\\arial.ttf",16);
	font=TTF_OpenFont("c:\\windows\\fonts\\msjh.ttc",16);
	if(!font) debug("error:%s",SDL_GetError());
}

/******************************************/

//回傳在cursor的指標
char *utf8ToCursor(char *utf8Text,int cursor){
	char *out=utf8Text;
	for(int i=0;i<cursor;i++){
		do{
			out++;
		}
		while(!((*out ^ 0b10000000) & 0b11000000) && *out!='\0');
	}
	return out;
}

//刪除utf8字串的第幾個字 cursor: a|b del'a' is 1; if cursor==0 is max
void utf8Backspace(char *utf8Text,int _cursor){
	if(!_cursor || *utf8Text=='\0' || !utf8Text) return;
	int cursor;
	if(_cursor>SDL_utf8strlen(utf8Text))
		cursor=SDL_utf8strlen(utf8Text);
	else cursor=_cursor;

	char *t=(char*)malloc(sizeof(char)*1024);
	strcpy(t,utf8Text);
	char *_t=t;
	char *u=NULL;
	for(int i=0;i<cursor;i++){
		if(i==cursor-1) u=t;
		t++;
		while(!((*t ^ 0b10000000) & 0b11000000) && *t!='\0') t++;
	}

	*(utf8Text+(u-_t))='\0';
	strcat(utf8Text,t);
	free(_t);
}

//回傳給定的X座標應位於那個游標位置
int textBoxCursor(const TextBox *textBox,int cx){
	int w;
	char *t=(char*)malloc(sizeof(char)*1024);
	strcpy(t,textBox->text);

	int i=SDL_utf8strlen(textBox->text)+1;
	do{
		TTF_GetStringSize(font,t,0,&w,NULL);
		utf8Backspace(t,1024);
		i--;
	}while(cx<textBox->x+4+w && i!=0);

	free(t);
	return i;
}

void renderButton(const Button *button){
	SDL_FRect fr;

	setFr(fr,button->x,button->y,button->tt?button->tt->w+8:58,button->tt?button->tt->h+8:TTF_GetFontHeight(font)+8);
	SDL_SetRenderDrawColor(renderer,80,80,80,255);
	SDL_RenderFillRect(renderer,&fr);

	setFr(fr,button->x+2,button->y+2,button->tt?button->tt->w+4:54,button?button->tt->h+4:TTF_GetFontHeight(font)+4);
	SDL_SetRenderDrawColor(renderer,230,230,230,255);
	SDL_RenderFillRect(renderer,&fr);

	if(button->tt){
		setFr(fr,button->x+4,button->y+4,button->tt->w,button->tt->h);
		SDL_RenderTexture(renderer,button->tt,NULL,&fr);
	}
}

void renderTabel(const Label *label){
	SDL_FRect fr;
	if(label->tt){
		setFr(fr,label->x,label->y,label->tt->w,label->tt->h);
		SDL_RenderTexture(renderer,label->tt,NULL,&fr);
	}
}

void renderTextBox(const TextBox *textBox){
	SDL_FRect fr;

	setFr(fr,textBox->x,textBox->y,textBox->w,TTF_GetFontHeight(font)+8);
	SDL_SetRenderDrawColor(renderer,80,80,80,255);
	SDL_RenderFillRect(renderer,&fr);

	setFr(fr,textBox->x+2,textBox->y+2,textBox->w-4,TTF_GetFontHeight(font)+4);
	if(inputCell!=textBox) SDL_SetRenderDrawColor(renderer,170,170,170,255);
	else SDL_SetRenderDrawColor(renderer,190,190,190,255);
	SDL_RenderFillRect(renderer,&fr);

	if(textBox->tt){
		setFr(fr,textBox->x+4,textBox->y+4,textBox->tt->w,textBox->tt->h);
		SDL_RenderTexture(renderer,textBox->tt,NULL,&fr);
	}

	if(inputCell==textBox && textBox->sc){
		SDL_SetRenderDrawColor(renderer,0,0,0,255);
		
		int w;
		char *t=(char*)malloc(sizeof(char)*1024);
		strcpy(t,textBox->text);
		for(int i=0;i<SDL_utf8strlen(textBox->text)-textBox->cursor;i++){
			utf8Backspace(t,1024);
		}
		TTF_GetStringSize(font,t,0,&w,NULL);

		SDL_RenderLine(
			renderer,
			textBox->x+4+w,
			textBox->y+4,
			textBox->x+4+w,
			textBox->y+TTF_GetFontHeight(font)
		);
	}
}

void rendering(){
	SDL_SetRenderDrawColor(renderer,200,200,200,255);
	SDL_RenderClear(renderer);

	for(int i=0;i<CLS_Len(list);i++){
		Cell cell=*(Cell**)CLS_Get(list,i);
		if(!cellToShow(cell)) continue;
		switch(cellToType(cell)){
			case BUTTON:
				renderButton((Button*)cell);
				break;
			case TABEL:
				renderTabel((Label*)cell);
				break;
			case TEXTBOX:
				renderTextBox((TextBox*)cell);
				break;
		}
	}

	SDL_RenderPresent(renderer);
}

/******************************************/

//每{500}毫秒此函式會被呼叫一次。用於標記是否顯示游標(sc)。
//並傳送一個自訂事件通知渲染器渲染游標。
unsigned int textBoxSc(void *cell,unsigned int id,unsigned int g){
	((TextBox*)cell)->sc=!((TextBox*)cell)->sc;
	SDL_Event event;
	event.type=SDL_EVENT_SC;
	SDL_PushEvent(&event);
	return g;
}

//使事件迴圈跑一次更新
void renewEvent(){
	//就是傳入一個自訂事件而已
	SDL_Event event;

	//暫時使用此事件
	//反正本來就無直接檢查是某是此事件
	//基本就是拿來更新事件迴圈用途
	event.type=SDL_EVENT_SC;
	SDL_PushEvent(&event);
}

void eventTreat(bool *_quit){
	SDL_Event event;

	if(SDL_WaitEvent(&event)){
		do{
			switch(event.type){
				case SDL_EVENT_QUIT:
					*_quit=true;
					break;
				case SDL_EVENT_MOUSE_BUTTON_DOWN:{
					SDL_FPoint p={event.button.x,event.button.y};

					for(int i=0;i<CLS_Len(list);i++){
						Cell *cell=*(Cell**)CLS_Get(list,i);

						if(cellToType(cell)==BUTTON){
							Button *button=(Button*)cell;
							SDL_FRect fr={button->x,button->y,button->tt->w+8,button->tt->h+8};
							if(SDL_PointInRectFloat(&p,&fr)) button->func();
						}
						else if(cellToType(cell)==TEXTBOX){
							TextBox *textBox=(TextBox*)cell;

							SDL_FRect fr={textBox->x,textBox->y,textBox->w,TTF_GetFontHeight(font)+8};
							if(SDL_PointInRectFloat(&p,&fr)){
								if(inputCell!=textBox){
									SDL_StartTextInput(window);
									timerId=SDL_AddTimer(500,textBoxSc,textBox);
								}
								else if(inputCell==textBox){
									textBox->cursor=textBoxCursor(textBox,p.x);
								}

								SDL_Rect rect={textBox->x+4,textBox->y+4,textBox->w-4,TTF_GetFontHeight(font)};
								SDL_SetTextInputArea(window,&rect,0);

								inputCell=textBox;
							}
							else if(inputCell==textBox){
								SDL_StopTextInput(window);
								SDL_RemoveTimer(timerId);
								inputCell=NULL;
							}
						}
					}
					break;
				}
				case SDL_EVENT_TEXT_INPUT:
					if(inputCell){
						char *t=(char*)malloc(sizeof(char)*1024);
						strcpy(t,inputCell->text);
						*utf8ToCursor(inputCell->text,inputCell->cursor)='\0';
						strcat(inputCell->text,event.text.text);
						strcat(inputCell->text,utf8ToCursor(t,inputCell->cursor));
						free(t);
						inputCell->cursor+=SDL_utf8strlen(event.text.text);
						RenewCell(inputCell);

						int w;
						TTF_GetStringSize(font,inputCell->text,0,&w,NULL);
						SDL_Rect rect={inputCell->x+4+w,inputCell->y+4,inputCell->w-4,TTF_GetFontHeight(font)};
						SDL_SetTextInputArea(window,&rect,0);
					}
					break;
				case SDL_EVENT_KEY_DOWN:
					if(inputCell){
						switch(event.key.key){
							case SDLK_LEFT:
								inputCell->cursor-=1;
								if(inputCell->cursor<0)
									inputCell->cursor=0;
								break;
							case SDLK_RIGHT:
								inputCell->cursor+=1;
								if(inputCell->cursor>SDL_utf8strlen(inputCell->text))
									inputCell->cursor=SDL_utf8strlen(inputCell->text);
								break;
							case SDLK_BACKSPACE:
								utf8Backspace(inputCell->text,inputCell->cursor);
								if(inputCell->cursor) inputCell->cursor--;
								RenewCell(inputCell);
								break;
							case SDLK_RETURN:
								if(inputCell){
									SDL_StopTextInput(window);
									SDL_RemoveTimer(timerId);
									inputCell=NULL;
								}
								break;
							case SDLK_V:
								if(event.key.mod & SDL_KMOD_CTRL){
									char *ct=SDL_GetClipboardText();
									char *t=(char*)malloc(sizeof(char)*1024);
									strcpy(t,inputCell->text);
									*utf8ToCursor(inputCell->text,inputCell->cursor)='\0';
									strcat(inputCell->text,ct);
									strcat(inputCell->text,utf8ToCursor(t,inputCell->cursor));
									inputCell->cursor+=SDL_utf8strlen(ct);
									RenewCell(inputCell);
									free(t);
								}
								break;
						}
					}
			}
			debug("type:%d\n",event.type);
		}while(SDL_PollEvent(&event));
	}
}

void quit(){
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void Loop(){
	bool _quit=false;
	while(!_quit){
		eventTreat(&_quit);

		rendering();
	}
	quit();
}

/******************************************/

Button *NewButton(int x,int y,char *text,void (*func)(void)){
	Button *out=(Button*)malloc(sizeof(Button));
	out->type=BUTTON; out->show=true;
	out->x=x; out->y=y; out->text=text; out->func=func;

	SDL_Surface *sf=TTF_RenderText_Blended(font,text,0,(SDL_Color){0,0,0,255});
	out->tt=SDL_CreateTextureFromSurface(renderer,sf);
	SDL_DestroySurface(sf);

	CLS_Psh(list,&out);	//*(Button**)
	return out;
}

Label *NewLabel(int x,int y,char *text){
	Label *out=(Label*)malloc(sizeof(Label));
	out->type=TABEL; out->show=true;
	out->x=x; out->y=y; out->text=text; out->max_w=300;

	SDL_Surface *sf=TTF_RenderText_Blended_Wrapped(font,text,0,(SDL_Color){0,0,0,255},out->max_w);
	out->tt=SDL_CreateTextureFromSurface(renderer,sf);
	SDL_DestroySurface(sf);

	CLS_Psh(list,&out);	//*(Tabel**)
	return out;
}

TextBox *NewTextBox(int x,int y,int w){
	TextBox *out=(TextBox*)malloc(sizeof(TextBox));
	out->type=TEXTBOX; out->show=true;
	out->x=x; out->y=y; out->w=w; out->text=(char*)malloc(sizeof(char)*1024);
	out->text[0]='\0'; out->cursor=0; out->sc=true;

	out->tt=NULL;

	CLS_Psh(list,&out);	//*(TextBox**)
	return out;
}

Canvas *NewCanvas(int x,int y,int w,int h){
	Canvas *out=(Canvas*)malloc(sizeof(Canvas));
	out->type=CANVAS; out->show=true;
	out->x=x; out->y=y; out->w=w; out->h=h;

	CLS_Psh(list,&out);	//*(Canvas**)
	return out;
}

void RenewCell(Cell cell){
	switch(cellToType(cell)){
		case BUTTON:{
			Button *button=(Button*)cell;
			SDL_Surface *sf=TTF_RenderText_Blended(font,button->text,0,(SDL_Color){0,0,0,255});
			button->tt=SDL_CreateTextureFromSurface(renderer,sf);
			SDL_DestroySurface(sf);
			break;
		}
		case TABEL:{
			Label *label=(Label*)cell;
			debug("%s",label->text);
			SDL_Surface *sf=TTF_RenderText_Blended_Wrapped(font,label->text,0,(SDL_Color){0,0,0,255},label->max_w);
			label->tt=SDL_CreateTextureFromSurface(renderer,sf);
			SDL_DestroySurface(sf);
			break;
		}
		case TEXTBOX:{
			TextBox *textBox=(TextBox*)cell;
			SDL_Surface *sf=TTF_RenderText_Blended(font,textBox->text,0,(SDL_Color){0,0,0,255});
			textBox->tt=SDL_CreateTextureFromSurface(renderer,sf);
			SDL_DestroySurface(sf);
			break;
		}
	}
	renewEvent();
}
