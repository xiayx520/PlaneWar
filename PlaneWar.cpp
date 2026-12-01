// 灰机大战.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
#include <stdio.h>
#include<stdlib.h>
#include<easyx.h>
#include<Windows.h>
#include<time.h>
#include<math.h>
#include<conio.h>
#pragma comment(lib,"Winmm.lib")// 引用 Windows Multimedia API
#define PI 3.1415926
#define HEIGHT 720
#define WIDTH 1280
struct AirCraft
{
    int x, y;
    int width, height;
    int speed;
    int new_born_flg;
    int life;
};
AirCraft plane, ufo1, ufo2, ufo3;
typedef struct Bullet
{
    float x, y;
    float vx, vy;
    int damage;
    int isExist;
    struct Bullet* pnext;
}*linkBullet;
linkBullet plane_bullet_list = NULL;
linkBullet ufo1_bullet_list = NULL;
linkBullet ufo2_bullet_list = NULL;
struct vector
{
    float x, y;
};
struct triangle
{
    float ax, ay, bx, by, cx, cy;
};
enum GAMEINPUT
{
    NOINPUT = 0X0,
    UPINPUT = 0X1,
    DOWNINPUT = 0X2,
    LEFTINPUT = 0X4,
    RIGHTINPUT = 0X8,
    FIREINPUT = 0X10
};
int PLANE_LIFE = 100;
int UFO1_LIFE = 1500;
int UFO2_LIFE = 150;
int UFO3_LIFE = 100;
int input = NOINPUT;
int score = 0;
int game_over = 0;
IMAGE im_bk, im_plane, temp_image, im_ufo1, im_ufo2, im_ufo3,
im_planebullet, im_ufo1bullet, im_ufo2bullet;
void dataInit();
void loadRes();
void drawAlpha(IMAGE* dstimg, int x, int y, IMAGE* srcimg);
void showAircraft();
void getInput();
void dealInput();
void ctrlFps(int start_time);
void ufo1Move();
void ufo2Move();
void ufo3Move();
void showBullet();
void listPushBack(linkBullet &pplist, linkBullet newNode);
linkBullet createPlaneBullet(float vx, float vy);
linkBullet createUfo1Bullet(float vx, float vy);
linkBullet createUfo2Bullet(float vx, float vy);
void listChangeXY(linkBullet &plist);
void listRemoveNode(linkBullet &list);
void bulletHitUfo(AirCraft &tmp);
void aircraftReborn(AirCraft &tmp, int life);
void aircraftLifeJudge();
void bulletHitPlane(linkBullet &bullet_list);
void playShootMusic();
void playBgmMusic();
void playBoom1Music();
void playBoom2Music();
void playBoom3Music();
void showBeginPicture();
void ufosCrashJudge();
//初始化数据
void dataInit()
{
    plane.x = 650, plane.y = 450, plane.width = 120, plane.height = 120, plane.speed = 10, plane.life = PLANE_LIFE, plane.new_born_flg = 1;
    ufo1.x = 0, ufo1.y = 0, ufo1.width = 300, ufo1.height = 150, ufo1.speed = 1, ufo1.life = UFO1_LIFE, ufo1.new_born_flg = 1;
    ufo2.x = 350, ufo2.y = 0, ufo2.width = 150, ufo2.height = 50, ufo2.speed = 4, ufo2.life = UFO2_LIFE, ufo2.new_born_flg = 1;
    ufo3.x = 450, ufo3.y = 200, ufo3.width = 100, ufo3.height = 60, ufo3.speed = 10, ufo3.life = UFO3_LIFE, ufo3.new_born_flg = 1;
}
//加载资源
void loadRes()
{
    loadimage(&im_bk, "res/background.png");
    loadimage(&temp_image, "res/background.png");
    loadimage(&im_plane, "res/plane.png");
    loadimage(&im_ufo1, "res/ufo1.png");
    loadimage(&im_ufo2, "res/ufo2.png");
    loadimage(&im_ufo3, "res/ufo3.png");
    loadimage(&im_planebullet, "res/plane_bullet.png");
    loadimage(&im_ufo1bullet, "res/ufo1_bullet.png");
    loadimage(&im_ufo2bullet, "res/ufo2_bullet.png");
}
// 根据透明度绘图
void drawAlpha(IMAGE* dstimg, int x, int y, IMAGE* srcimg)
{
    // 变量初始化
    DWORD* dst = GetImageBuffer(dstimg);
    DWORD* src = GetImageBuffer(srcimg);
    int src_width = srcimg->getwidth();
    int src_height = srcimg->getheight();
    int dst_width = (dstimg == NULL ? getwidth() : dstimg->getwidth());
    int dst_height = (dstimg == NULL ? getheight() : dstimg->getheight());
    // 计算贴图的实际长宽
    int iwidth = (x + src_width > dst_width) ? dst_width - x : src_width;
    // 处理超出右边界
    int iheight = (y + src_height > dst_height) ? dst_height - y : src_height;
    // 处理超出下边界
    if (x < 0) { src += -x; iwidth -= -x; x = 0; }
    // 处理超出左边界
    if (y < 0) { src += src_width * -y; iheight -= -y; y = 0; }
    // 处理超出上边界
    // 修正贴图起始位置
    dst += dst_width * y + x;
    // 实现透明贴图
    for (int iy = 0; iy < iheight; ++iy)
    {
        for (int i = 0; i < iwidth; ++i)
        {
            int sa = ((src[i] & 0xff000000) >> 24);//获取阿尔法值
            if (sa != 0)//假如是完全透明就不处理
                if (sa == 255)//假如完全不透明则直接拷贝
                    dst[i] = src[i];
                else//真正需要阿尔法混合计算的图像边界才进行混合
                    dst[i] = ((((src[i] & 0xff0000) >> 16) + ((dst[i] & 0xff0000) >> 16)
                        * (255 - sa) / 255) << 16) | ((((src[i] & 0xff00) >> 8) + ((dst[i] & 0xff00) >>
                            8) * (255 - sa) / 255) << 8) | ((src[i] & 0xff) + (dst[i] & 0xff) * (255 - sa) /
                                255);
        }
        dst += dst_width;
        src += src_width;
    }
}
//绘制飞机
void showAircraft()
{
    drawAlpha(&temp_image, 0, 0, &im_bk);
    drawAlpha(&temp_image, plane.x, plane.y, &im_plane);
    drawAlpha(&temp_image, ufo1.x, ufo1.y, &im_ufo1);
    drawAlpha(&temp_image, ufo2.x, ufo2.y, &im_ufo2);
    drawAlpha(&temp_image, ufo3.x, ufo3.y, &im_ufo3);
}
//绘制发出来的子弹
void showBullet()
{
    bulletHitUfo(ufo1);
    bulletHitUfo(ufo2);
    bulletHitUfo(ufo3);

    bulletHitPlane(ufo1_bullet_list);
    bulletHitPlane(ufo2_bullet_list);


    listChangeXY(plane_bullet_list);
    listRemoveNode(plane_bullet_list);
    for (linkBullet cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_image, cur->x, cur->y, &im_planebullet);
    }

    listChangeXY(ufo1_bullet_list);
    listRemoveNode(ufo1_bullet_list);
    for (linkBullet cur = ufo1_bullet_list; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_image, cur->x, cur->y, &im_ufo1bullet);
    }

    listChangeXY(ufo2_bullet_list);
    listRemoveNode(ufo2_bullet_list);
    for (linkBullet cur = ufo2_bullet_list; cur != NULL; cur = cur->pnext)
    {
        drawAlpha(&temp_image, cur->x, cur->y, &im_ufo2bullet);
    }
}
//获取按键
void getInput()
{
    int reload_time = 300;
    static int fire_start = 0;
    int tmp = clock();
    if (GetAsyncKeyState('W') & 0x8000)
        input |= UPINPUT;
    if (GetAsyncKeyState('S') & 0x8000)
        input |= DOWNINPUT;
    if (GetAsyncKeyState('A') & 0x8000)
        input |= LEFTINPUT;
    if (GetAsyncKeyState('D') & 0x8000)
        input |= RIGHTINPUT;
    if (GetAsyncKeyState(VK_SPACE) & 0x8000)
    {
        if (tmp - fire_start >= reload_time)
        {
            input |= FIREINPUT;
            fire_start = tmp;
        }
    }
}
//操作飞机
void dealInput()
{
    if ((input & UPINPUT) && plane.y >= 0)
        plane.y -= plane.speed;
    if ((input & DOWNINPUT) && (plane.y < HEIGHT - plane.height))
        plane.y += plane.speed;
    if ((input & LEFTINPUT) && (plane.x + plane.width / 2 > 0))
        plane.x -= plane.speed;
    if ((input & RIGHTINPUT) && (plane.x < WIDTH - plane.width / 2))
        plane.x += plane.speed;
    if (input & FIREINPUT)
    {
        playShootMusic();
        listPushBack(plane_bullet_list, createPlaneBullet(0, -20));
        listPushBack(plane_bullet_list, createPlaneBullet(10, -17.32));
        listPushBack(plane_bullet_list, createPlaneBullet(-10, -17.32));
    }
    input = NOINPUT;
}
void ufo1Move()
{
    static int cnt = 0;
    int ufo1_reload_cnt = 80;
    int ufo1_firenum = 20;
    static int dir = 1;
    if (ufo1.new_born_flg == 1)
    {
        ufo1.new_born_flg = 0;
        ufo1.x = rand() % (WIDTH - ufo1.width);
        ufo1.y = -50;
    }
    if (ufo1.y > 150)
        dir = 0;
    else if (ufo1.y < -ufo1.height)
    {
        dir = 1;
        ufo1.new_born_flg = 1;
    }
    if (dir == 1)
        ufo1.y += ufo1.speed;
    else
        ufo1.y -= ufo1.speed;
    if (cnt++ % ufo1_reload_cnt == 0)
    {
        for (int i = 0; i < ufo1_firenum; i++)
        {
            float angle = 2 * i * PI / ufo1_firenum;
            float vx = 5 * sin(angle);
            float vy = 5 * cos(angle);
            listPushBack(ufo1_bullet_list, createUfo1Bullet(vx, vy));
        } 
    }
    if (cnt > 99999)
        cnt = 0;
}
void ufo2Move()
{
    //函数结束静态局部变量不会消失，每次调用函数不用重新分配空间
    static int step = ufo2.speed;
    static int cnt = 0;
    int ufo2_reload_time = 30;
    if (ufo2.new_born_flg == 1)
    {
        ufo2.new_born_flg = 0;
        ufo2.x = rand() % (WIDTH - ufo2.width);
        ufo2.y = -ufo2.height;
    }
    if (ufo2.x <= 0 || ufo2.x + ufo2.width >= WIDTH)
        step = -step;
    if (ufo2.y >= HEIGHT)
        ufo2.new_born_flg = 1;
    ufo2.x += step;
    ufo2.y += 1;
    if (cnt++ % ufo2_reload_time == 0)
    {
        listPushBack(ufo2_bullet_list, createUfo2Bullet(0,30));
    }
    if (cnt > 99999)
        cnt = 0;
}
void ufo3Move()
{
    static float dist_x = 0, dist_y = 0;
    static float temp_x = 0, temp_y = 0;
    static float vx = 0, vy = 0;
    float step = 1000 / ufo3.speed;
    if (ufo3.new_born_flg == 1)
    {
        ufo3.new_born_flg = 0;
        temp_x = rand() % (WIDTH - ufo3.height);
        temp_y = -ufo3.height;
        dist_x = plane.x - temp_x;
        dist_y = plane.y - temp_y;
        vx = dist_x / step;
        vy = dist_y / step;
    }
    temp_x += vx;
    temp_y += vy;
    ufo3.x = (int)(temp_x + 0.5);
    ufo3.y = (int)(temp_y + 0.5);
    if (ufo3.x + ufo3.width <= 0)
        ufo3.new_born_flg = 1;
    else if (ufo3.x >= WIDTH + ufo3.width)
        ufo3.new_born_flg = 1;
    else if (ufo3.y >= HEIGHT)
        ufo3.new_born_flg = 1;
}
//在某链表尾部插入一个数据
void listPushBack(linkBullet &plist, linkBullet newNode)
{
    if (plist == NULL)
    {
        plist = newNode;
        return;
    }
    linkBullet cur = plist;
    while (cur->pnext != NULL)
        cur = cur->pnext;
    cur->pnext = newNode;
}
//飞机发射的子弹，增加一个节点
linkBullet createPlaneBullet(float vx, float vy)
{
    linkBullet p = (linkBullet)malloc(sizeof(Bullet));
    if (!p)
        return p;
    p->x = plane.x + plane.height / 2 - 10;
    p->y = plane.y;
    p->vx = vx;
    p->vy = vy;
    p->damage = 50;
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}
//ufo1发射的子弹，增加一个节点
linkBullet createUfo1Bullet(float vx, float vy)
{
    linkBullet p = (linkBullet)malloc(sizeof(Bullet));
    if (!p)
        return p;
    p->x = ufo1.width / 2 + ufo1.x;
    p->y = ufo1.height / 2 + ufo1.y;
    p->vx = vx;
    p->vy = vy;
    p->damage = 10;
    p->isExist = 1; 
    p->pnext = NULL;
    return p;
}
//ufo2发射的子弹，增加一个节点
linkBullet createUfo2Bullet(float vx, float vy)
{
    linkBullet p = (linkBullet)malloc(sizeof(Bullet));
    if (!p)
        return p;
    p->x = ufo2.width / 2 + ufo2.x;
    p->y = ufo2.height / 2 + ufo2.y;
    p->vx = vx;
    p->vy = vy;
    p->damage = 20;
    p->isExist = 1;
    p->pnext = NULL;
    return p;
}
//修改某链中所有节点的坐标
void listChangeXY(linkBullet &plist)
{
    if (plist == NULL)
        return;
    linkBullet cur = plist;
    while (cur != NULL)
    {
        cur->x += cur->vx;
        cur->y += cur->vy;
        if ((cur->y<-im_planebullet.getheight()*1.5) || (cur->y>HEIGHT*1.5) || (cur->x<-im_planebullet.getwidth()*1.5) || (cur->x>WIDTH*1.5))
            cur->isExist = 0;
        cur = cur->pnext;
    }
}
//删除链表中isExist为0的节点
void listRemoveNode(linkBullet &list)
{
    if (list == NULL)
        return;
    linkBullet cur = list;//cur先指向第一个节点
    linkBullet prev = NULL; // prev指向上一个节点的指针
    while (cur != NULL)
    {
        if (cur->isExist == 0)
        {
            if (list == cur)
            {
                list = cur->pnext;//让下一个节点作为头结点 ，如果没有节点，则链表为空
                free(cur);
                cur = list;
            }
            else
            {
                prev->pnext = cur->pnext;//记录下一个节点的地址
                free(cur); //释放当前节点空间
                cur = prev; // 当前节点变成前一个节点
            }
        }
        else//如果不需要删除节点，储存当前节点为前一个节点，然后指向下一个节点
        {
            prev = cur;
            cur = cur->pnext;
        }
    }
}
//显示帧率
void ctrlFps(int start_time) 
{
    clock_t running_time = clock() - start_time;
    if (13 - running_time >= 0)
        Sleep(13 - running_time);
    TCHAR time_test[50];
    int FPS = 1000 / (clock() - start_time);
    _stprintf_s(time_test,("FPS:%d"),FPS);
    settextstyle(20, 0, ("黑体"));
    outtextxy(0, 0, time_test);
}
//判断飞机的子弹是否击中UFO
void bulletHitUfo(AirCraft &tmp)
{
    for (linkBullet cur = plane_bullet_list; cur != NULL; cur = cur->pnext)
    {
        if ((cur->x > tmp.x) && (cur->x < tmp.x + tmp.width))
        {
            if ((cur->y > tmp.y) && (cur->y < tmp.y + tmp.height))
            {
                tmp.life -= cur->damage;
                cur->isExist = 0;
            }
        }
    }
}
//飞行器重生 参数为飞行器的地址，以及重生的血量
void aircraftReborn(AirCraft &tmp, int LIFE)
{
    tmp.new_born_flg = 1;
    tmp.life = LIFE;
}
//飞行器生存判断
void aircraftLifeJudge()
{
    if (ufo1.life <= 0)
    {
        playBoom1Music();
        aircraftReborn(ufo1, UFO1_LIFE);
        score += ufo1.life;
    }  
    if (ufo2.life <= 0)
    {
        playBoom2Music();
        aircraftReborn(ufo2, UFO2_LIFE);
        score += ufo2.life;
    }
    if (ufo3.life <= 0)
    {
        playBoom3Music();
        aircraftReborn(ufo3, UFO3_LIFE);
        score += ufo3.life;
    }
    if (plane.life <= 0)
    {
        game_over = 1;
    }
}
//2个向量的叉乘，结果仍然是向量，正负可以表示方向
float crossProduct(vector a, vector b)
{
    float tmp = a.x * b.y - a.y * b.x;
    return tmp;
}
//传入2组坐标，生成向量
vector getVector(float x1, float y1, float x2, float y2)
{
    vector tmp;
    tmp.x = x2 - x1;
    tmp.y = y2 - y1;
    return tmp;
}
//判断点(x,y)是否在三角形内
int isPointInTriangle(triangle tri, float x, float y)
{
    vector pa = getVector(x, y, tri.ax, tri.ay);//向量pa，是a-p
    vector pb = getVector(x, y, tri.bx, tri.by);//向量pb，是b-p
    vector pc = getVector(x, y, tri.cx, tri.cy);//向量pc，是c-p
    float t1 = crossProduct(pa, pb);
    float t2 = crossProduct(pb, pc);
    float t3 = crossProduct(pc, pa);
    return t1 * t2 >= 0 && t1 * t3 >= 0 && t2 * t3 >= 0;
}
//根据飞机图片的x 与 y坐标 来构建一个三角形，用于碰撞判断
triangle getPlaneTriangle()
{
    triangle tmp;
    //a 是最上边的点，b 是右下， c是左下。
    tmp.ax = plane.x + plane.width / 2;
    tmp.ay = plane.y;
    tmp.bx = plane.x + plane.width;
    tmp.by = plane.y + plane.height;
    tmp.cx = plane.x;
    tmp.cy = plane.y + plane.height;
    return tmp;
}
//判断UFO的子弹是否击中飞机，执行相应的加分与减命的操作
void bulletHitPlane(linkBullet &bullet_list)
{
    for (linkBullet cur = bullet_list; cur != NULL; cur = cur->pnext)
    {
         if ((cur->x >= plane.x) && (cur->x <= plane.x + plane.width))
        {
            if ((cur->y >= plane.y) && (cur->y <= plane.y + plane.height))
            {
                triangle tri = getPlaneTriangle();
                if (isPointInTriangle(tri, cur->x, cur->y))
                {
                    plane.life -= cur->damage;
                    cur->isExist = 0;
                }
            }
        }
    }
}
//UFO是否与飞机碰撞 判断UFO下方中间的点,中间偏左与中间偏右的点，是否处于飞行器的范围内
void ufoCrash(AirCraft &tmp)
{
    triangle tri = getPlaneTriangle();//获取飞机的三角形参数
    if (isPointInTriangle(tri, tmp.x + tmp.width / 2, tmp.y + tmp.height)
    || isPointInTriangle(tri, tmp.x + tmp.width / 4, tmp.y + tmp.height/ 2)
    || isPointInTriangle(tri, tmp.x + tmp.width - tmp.width / 4, tmp.y + tmp.height / 2))
    {
        plane.life -= PLANE_LIFE/2;//飞船掉一半的最大生命值
        tmp.life = 0;//产生撞击的UFO死掉
    }
}
//飞机的撞击判断
void ufosCrashJudge()
{
    ufoCrash(ufo1);
    ufoCrash(ufo2);
    ufoCrash(ufo3);
}
//得分显示
void showScore(int x, int y, int score)
{
    TCHAR time_text[50];
    _stprintf_s(time_text, ("得分:%d"), score);
    settextstyle(60, 0, ("黑体"));
    outtextxy(x, y, time_text);
}
//生命显示
void showLife(int x, int y, int life)
{
    TCHAR time_text[50];
    _stprintf_s(time_text, ("血量:%d"), life);
    settextstyle(60, 0, ("黑体"));
    outtextxy(x, y, time_text);
}
void playBgmMusic()
{
    mciSendString(("close bgm"), NULL, 0, NULL);
    mciSendString(("open res/bgm.mp3 alias bgm"), NULL, 0, NULL);
    mciSendString(("play bgm repeat"), NULL, 0, NULL);
}
void playBoom1Music()
{
    mciSendString(("close boom"), NULL, 0, NULL);
    mciSendString(("open res/boom.mp3 alias boom"), NULL, 0, NULL);
    mciSendString(("play boom"), NULL, 0, NULL);
}
void playBoom2Music()
{
    mciSendString(("close boom2"), NULL, 0, NULL);
    mciSendString(("open res/boom2.mp3 alias boom2"), NULL, 0, NULL);
    mciSendString(("play boom2"), NULL, 0, NULL);
}
void playBoom3Music()
{
    mciSendString(("close boom3"), NULL, 0, NULL);
    mciSendString(("open res/boom3.mp3 alias boom3"), NULL, 0, NULL);
    mciSendString(("play boom3"), NULL, 0, NULL);
}
void playShootMusic()
{
    mciSendString(("close shoot"), NULL, 0, NULL);
    mciSendString(("open res/shoot.mp3 alias shoot"), NULL, 0, NULL);
    mciSendString(("play shoot"), NULL, 0, NULL);
}
//清理子弹函数实现
void clearBullet(linkBullet &list)
{
    if (list == NULL)
        return;
    linkBullet cur = list;
    while (cur != NULL)
    {
        cur->isExist = 0;
        cur = cur->pnext;
    }
    listRemoveNode(list);
}
//清理所有在场的子弹
void clearAllBullet()
{
    clearBullet(plane_bullet_list);
    clearBullet(ufo1_bullet_list);
    clearBullet(ufo2_bullet_list);
}
//结束界面
void showGameOver()
{
    settextcolor(BGR(0xFFEC8B));
    settextstyle(80, 0, ("微软雅黑"));
    outtextxy(WIDTH / 2 - 160, 280, ("GAME OVER"));
    outtextxy(WIDTH / 2 - 160, 360, ("按'k'键继续"));
    FlushBatchDraw(); 
    while (_getch() != 'k');//等待用户输入
    score = 0;
    game_over = 0;
    dataInit();
    clearAllBullet();
    showBeginPicture();
}
//显示开场界面
void showBeginPicture()
{
    playBgmMusic();
    drawAlpha(&temp_image,0,0,&im_bk);
    drawAlpha(&temp_image, 250, 500, &im_plane);
    drawAlpha(&temp_image, 150, 100, &im_ufo1);
    drawAlpha(&temp_image, 100, 320, &im_ufo2);
    drawAlpha(&temp_image, 410, 320, &im_ufo3);
    putimage(0, 0, &temp_image);
    setbkmode(TRANSPARENT);// 字体透明
    settextcolor(BGR(0xFFEC8B));
    settextstyle(80, 0, ("微软雅黑"));
    outtextxy(WIDTH / 2 , 100, ("灰机大战"));
    settextstyle(40, 0, ("黑体"));
    settextcolor(0xFFA500);
    outtextxy(WIDTH / 2, 280, ("W、S、A、D 移动"));
    outtextxy(WIDTH / 2, 340, ("空格发射子弹"));
    outtextxy(WIDTH / 2, 400, ("按任意键继续"));
    FlushBatchDraw();
    system("pause");
}
int main()
{
    clock_t start_time;
    dataInit();
    initgraph(WIDTH, HEIGHT);
    loadRes(); 
    showBeginPicture();
    BeginBatchDraw(); //函数用于开始批量绘图，执行后任何绘图操作都将暂时不输出到屏幕上
    srand(time(NULL));
    while (1)
    {
        start_time = clock();
        ufo1Move();
        ufo2Move();
        ufo3Move();
        getInput();
        dealInput(); 
        showAircraft();
        showBullet();
        putimage(0, 0, &temp_image);
        showScore(450, 0, score);
        ufosCrashJudge(); 
        aircraftLifeJudge();
        ctrlFps(start_time);
        showLife(950, 0, plane.life);
        FlushBatchDraw(); //函数用于执行未完成的绘制任务，执行批量绘制
        if (game_over == 1)
            showGameOver();
    }
    EndBatchDraw();//函数用于结束批量绘制并执行未完成的绘制任务
    system("pause");
    closegraph();
    return 0;
}
