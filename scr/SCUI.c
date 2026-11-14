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
 * SCUI V1.0.0
 * 簡單C語言UI庫
 * 是CUI的簡化試行版本
 * 使用SDL3
 * 感謝SDL官方開源無私之精神
 */

/**
 * 小駝峰為私有物件
 */

#include "SDL3/SDL.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_rect.h"
#include "SDL3_ttf/SDL_ttf.h"
#include "CLS/CLS.h"
#include "SCUI.h"
#include<stdio.h>
#include<stdbool.h>

static SDL_Window *window;
static SDL_Renderer *renderer;
static CLS_List *list;
static TTF_Font *font;
static TextBox *inputCell=NULL;

#define setFr(FR,X,Y,W,H) do{fr.x=X;fr.y=Y;fr.w=W;fr.h=H;}while(0)
#define cellToType(/* Cell* */CELL) ((Button*)CELL)->type

#define debug(...) printf(__VA_ARGS__)

void Init(char *title,int w,int h){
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

void renderButton(Button *button){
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

void renderTabel(Tabel *tabel){
	SDL_FRect fr;
	if(tabel->tt){
		setFr(fr,tabel->x,tabel->y,tabel->tt->w,tabel->tt->h);
		SDL_RenderTexture(renderer,tabel->tt,NULL,&fr);
	}
}

void renderTextBox(TextBox *textBox){
	SDL_FRect fr;

	setFr(fr,textBox->x,textBox->y,textBox->w,TTF_GetFontHeight(font)+8);
	SDL_SetRenderDrawColor(renderer,80,80,80,255);
	SDL_RenderFillRect(renderer,&fr);

	setFr(fr,textBox->x+2,textBox->y+2,textBox->w-4,TTF_GetFontHeight(font)+4);
	SDL_SetRenderDrawColor(renderer,190,190,190,255);
	SDL_RenderFillRect(renderer,&fr);

	if(textBox->tt){
		setFr(fr,textBox->x+4,textBox->y+4,textBox->tt->w,textBox->tt->h);
		SDL_RenderTexture(renderer,textBox->tt,NULL,&fr);
	}
}

void rendering(){
	for(int i=0;i<CLS_Len(list);i++){
		Cell cell=*(Cell**)CLS_Get(list,i);
		switch(cellToType(cell)){
			case BUTTON:
				renderButton((Button*)cell);
				break;
			case TABEL:
				renderTabel((Tabel*)cell);
				break;
			case TEXTBOX:
				renderTextBox((TextBox*)cell);
				break;
		}
	}
}

/******************************************/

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
	debug("\n_t=%p",t);
	for(int i=0;i<cursor;i++){
		if(i==cursor-1) u=t;
		t++;
		while(!((*t ^ 0b10000000) & 0b11000000) && *t!='\0'){
			t++;
		}
	}
	debug(",t=%p,u=%p,*t=%d",t,u,*t);

	*(utf8Text+(u-_t))='\0';
	debug(",utf8=%s,t=%s",utf8Text,t);
	strcat(utf8Text,t);
	free(_t);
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
								SDL_StartTextInput(window);
								inputCell=textBox;
								SDL_Rect rect={textBox->x+4,textBox->y+4,textBox->w-4,TTF_GetFontHeight(font)};
								SDL_SetTextInputArea(window,&rect,0);
							}
						}
					}
					break;
				}
				case SDL_EVENT_TEXT_INPUT:
					if(inputCell){
						inputCell->cursor+=SDL_utf8strlen(event.text.text);
						strcat(((TextBox*)inputCell)->text,event.text.text);
						debug("%s\n",((TextBox*)inputCell)->text);
						RenewCell(inputCell);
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
						}
					}
			}
		}while(SDL_PollEvent(&event));
		if(inputCell) debug("%d ",inputCell->cursor);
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

		SDL_SetRenderDrawColor(renderer,200,200,200,255);
		SDL_RenderClear(renderer);

		rendering();

		SDL_RenderPresent(renderer);
	}
	quit();
}

/******************************************/

Button *CreateButton(int x,int y,char *text,void (*func)(void)){
	Button *out=(Button*)malloc(sizeof(Button));
	out->type=BUTTON;
	out->x=x; out->y=y; out->text=text; out->func=func;

	SDL_Surface *sf=TTF_RenderText_Blended(font,text,0,(SDL_Color){0,0,0,255});
	out->tt=SDL_CreateTextureFromSurface(renderer,sf);
	SDL_DestroySurface(sf);

	CLS_Psh(list,&out);	//*(Button**)
	return out;
}

Tabel *CreateTabel(int x,int y,char *text){
	Tabel *out=(Tabel*)malloc(sizeof(Tabel));
	out->type=TABEL;
	out->x=x; out->y=y; out->text=text; out->max_w=300;

	SDL_Surface *sf=TTF_RenderText_Blended_Wrapped(font,text,0,(SDL_Color){0,0,0,255},out->max_w);
	out->tt=SDL_CreateTextureFromSurface(renderer,sf);
	SDL_DestroySurface(sf);

	CLS_Psh(list,&out);	//*(Tabel**)
	return out;
}

TextBox *CreateTextBox(int x,int y,int w){
	TextBox *out=(TextBox*)malloc(sizeof(TextBox));
	out->type=TEXTBOX;
	out->x=x; out->y=y; out->w=w; out->text=(char*)malloc(sizeof(char)*1024);
	out->text[0]='\0'; out->cursor=0;

	out->tt=NULL;

	CLS_Psh(list,&out);	//*(TextBox**)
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
			Tabel *tabel=(Tabel*)cell;
			SDL_Surface *sf=TTF_RenderText_Blended(font,tabel->text,0,(SDL_Color){0,0,0,255});
			tabel->tt=SDL_CreateTextureFromSurface(renderer,sf);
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
}
