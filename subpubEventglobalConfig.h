#ifndef SUBPUBEVENTGLOBALCONFIG_H
#define SUBPUBEVENTGLOBALCONFIG_H

/*
    订阅发布消息 管理中心
 用例：
#include "subpubControl/subpubEventglobalConfig.h"
#include "subpubControl/subpubeventcenter.h"

--------------------订阅：------------------
                           // this 表示当前对象  EventTopics 所需订阅主题名
                           如：SubPubEventCenter::subscribe(this, "XXX");
SubPubEventCenter::subscribe(this, EventTopics);

------------------声明定义订阅主题事件处理函数:-------------
                        //Q_INVOKABLE 声明事件响应函数 关键字
                        //函数名 命名规则  onSubEvent+所需订阅主题名 如当前订阅是 主题为 "XXX"的数据
                        那么函数名应当是 onSubEventXXX   函数参数应与调用函数一致
                            Q_INVOKABLE void onSubEventXXX(const int &number);
Q_INVOKABLE void onSubEventXXX(const QString& msg);
Q_INVOKABLE void onSubEventXXX(const ClassA& a);
Q_INVOKABLE void onSubEventEventTopics(const <type T>& t);

--------------------发布：------------------
                           //Q_ARG(QString, data)  表示需要传参 类型和数据
                           SubPubEventCenter::publish(EventTopics, Q_ARG(QString, data));
*/

/*
 * 所需订阅主题 "HELLO"
 * 参数类型 QString
 */
#define PS_EVENT_HELLO "HELLO"
/*
 *
#include "....../subpubeventcenter.h"
订阅
SubPubEventCenter::subscribe(this, PS_EVENT_HELLO);
订阅事件处理函数
Q_INVOKABLE void onSubEvent_HELLO(const QString& msg);
发布信息
SubPubEventCenter::publish(PS_EVENT_HELLO, Q_ARG(QString, data));
*/

//-------------窗口菜单事件---------------
// 文件菜单
#define PS_EVENT_RESETWINDOWS "ResetWindows" //重置窗口
#define PS_EVENT_OPENMOCAPFILE "OpenMocapFile" //打开xtk文件
#define PS_EVENT_SAVEMOCAPFILE "SaveMocapFile"
#define PS_EVENT_IMPORT_WEIGH_TFILE "ImportWeightFile" //导入权重文件
//
#define PS_EVENT_RECONALLFRAMES "ReconAllFrames"
#define PS_EVENT_CLEAN_FRAMES_TOOFEWMARKER "CleanFramesTooFewMarker"
#define PS_EVENT_CLEAN_FRAMES_TOOFEWCAMERA "CleanFramesTooFewCamera"

//-------------窗口菜单事件 指令集---------------
#define PS_EVENT_MENU_CONNECT_COMMAND "MenuConnectCommand" //菜单->连接
#define PS_EVENT_MENU_DATA_LABEL_COMMAND "MenuDataLabelCommand" //  菜单->数据->Label

// dock 窗口 按钮事件
#define PS_EVENT_LABEL_COMMAND "LabelCommand" // Dock Label  操作按钮事件
#define PS_EVENT_SUBJECT_COMMAND "SubjectCommand" // Dock subject 右键菜单事件

//线程任务事件
#define PS_EVENT_MOCAPDATA_THREADDONE "OpenMocapDataStub"

#define PS_EVENT_WORKER_THREAD_DONE "WorkerThreadDone" // 任务线程结束通知

// GUI 日志打印显示 事件
#define PS_LOG_TO_GUI "LogToGui"

//业务处理事件通知
#define PS_EVENT_SUBJECT_CHANGE_OBJ_CHOICE "SubjectChangeObjChoice" //切换对应的角色或者道具属性

#define PS_EVENT_OPT_COMBOX_CHANGE "OptComboxChange" // 当前属性页面需要显示的属性页

#define PS_EVENT_OBJ_PROPERTY_CHANGE "ObjPropertyChange" // actor或者 prop 属性改变

#define PS_EVENT_VIEW_CAM_PROPERTY_CHANGE "ViewCamPropertyChange" // viewCam 属性改变

#define PS_EVNET_VIEW_3D_PROPERTY_CHANGE "View3DPropertyChange" // view3D 属性改变

#define PS_EVENT_UPDATE_MOCAP_FRAME_DATA "UpdateMocapFrameData" //更新动捕 帧数据(某一帧)

#define PS_EVENT_TIMELINE_FRAME_CHANGE "TimelineFrameChange" //帧数据 进度条改变 更新帧数据 容器 下标

#define PS_EVENT_GRAPH_TIMELINE_FRAME_CHANGE "GraphTimelineFrameChange" //由Graph窗口触发，帧数据 进度条改变 更新帧数据 容器 下标

#define PS_EVENT_DO_THEAPP_IO "DoTheAppIO" //处理theApp相关业务数据

#define PS_EVENT_CUR_SEL_OBJECT "CurSelObject" // 当前框选对象

#define PS_EVENT_ADD_GRAPH_UNDO_STACK "GraphEdUndoStackAdd" //添加UndoRedo

#define PS_EVENT_DATAENGINE_CLOSED "DataEngineClosed" // 数据引擎关闭 及数据清理后的事件通知(用于通知各自界面数据刷新)

#define PS_EVENT_CAM_VIEW_SEL_CHANGED "CamViewSelChanged" // 2d相机窗口，相机选择事件

#define PS_EVENT_DATA_CROPED "MocapDataCropped" //数据裁切
#endif // SUBPUBEVENTGLOBALCONFIG_H
