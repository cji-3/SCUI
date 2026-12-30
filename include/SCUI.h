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

#ifndef SCUI_H
#define SCUI_H

//為了cpp
#ifdef __cplusplus
extern "C"{
#endif

#include<stdbool.h>

typedef struct SDL_Texture SDL_Texture;

/**
 * \brief 初始化
 * \param title 視窗標題
 * \param w 視窗寬度
 * \param h 視窗高度
 */
void Init(const char *title,int w,int h);

/**
 * \brief 在一切設定完成後進入Loop
 */
void Loop();

//Cell就是元件的指標
typedef void *Cell;

typedef enum Type{
	BUTTON,
	TABEL,
	TEXTBOX,
	CANVAS
}Type;

typedef struct Button{
	Type type;	/**< Read-only */
	bool show;
	int x;
	int y;
	char *text;
	void (*func)(void);
	SDL_Texture *tt;	/**< Read-only */
}Button;

/**
 * \brief 創建按鈕
 * \param x x座標
 * \param y y座標
 * \param text 文字
 * \param func 按下按鈕要做的事情(函式) 形式:void func(void);
 *
 * \return 按鈕物件
 */
Button *NewButton(int x,int y,char *text,void (*func)(void));

typedef struct Label{
	Type type;	/**< Read-only */
	bool show;
	int x;
	int y;
	char *text;
	int max_w;
	SDL_Texture *tt;	/**< Read-only */
}Label;

/**
 * \brief 創建標籤
 * \param x x座標
 * \param y y座標
 * \param text 文字
 *
 * \return 標籤物件
 */
Label *NewLabel(int x,int y,char *text);

typedef struct TextBox{
	Type type;	/**< Read-only */
	bool show;
	int x;
	int y;
	int w;
	char *text;
	SDL_Texture *tt;	/**< Read-only */
	int cursor;	/**< Read-only */	// |ab ->0 a|b ->1
	bool sc;	/**< Read-only */	//顯示游標？用於時間控制
}TextBox;

/**
 * \brief 創建輸入框
 * \param x x座標
 * \param y y座標
 * \param w 寬度
 *
 * \return 輸入框物件
 */
TextBox *NewTextBox(int x,int y,int w);

typedef struct Canvas{
	Type type;	/**< Read-only */
	bool show;
	int x;
	int y;
	int w;
	int h;
	SDL_Texture *texture;
}Canvas;

/**
 * \brief 創建畫布
 * \param x x座標
 * \param y y座標
 * \param w 寬度
 *
 * \return 畫布物件
 */
Canvas *NewCanvas(int x,int y,int w,int h);

/**
 * \brief 更新元件(Cell) 在您利用元件結構更改任何值時都需要此來更新它們
 * \param cell 要更新之元件
 */
void RenewCell(Cell cell);

//為了cpp
#ifdef __cplusplus
}
#endif

#endif
