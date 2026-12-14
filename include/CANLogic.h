#pragma once
#include <CANLibrary.h>
#include <CanObj/CanBlockInfo.hpp>
#include <CanObj/CanBlockCfg.hpp>
#include <CanObj/CanCtrlParam.hpp>
#include <CanObj/CanInfoParamPtr.hpp>
#include "CANFunc.h"
#include <DrakePinD.hpp>

extern CAN_HandleTypeDef hcan;
extern bool HAL_CAN_Send(can_object_id_t id, uint8_t *data, uint8_t length);

namespace CANLib
{
	static constexpr uint8_t CFG_CANObjectsCount = 6;
	
	DrakePinD can_rs({GPIOA, GPIO_PIN_15}, DrakePin::OutputOpenDrain, DrakePin::High);
	
	CANManager<CFG_CANObjectsCount> can_manager(&HAL_CAN_Send, &HAL_GetTick, &OnInterruptCtrl);
	
	CanBlockInfo obj_block_info(OnStaticInfoReq, OnDynamicInfoReq);
	CanBlockCfg obj_block_cfg(OnCfgSaveReset, block_cfg_table, block_cfg_table_count);
	
	CanCtrlParam<uint8_t> obj_turn_mode(SteeringRack::ChangeMode, SteeringRack::GetMode);
	CanCtrlParam<int16_t> obj_target_angle(SteeringRack::ChangeTarget, SteeringRack::GetTarget);
	CanInfoParamPtr<int16_t> obj_steering_angle_front(100, &SteeringRack::angleMasterInt);
	CanInfoParamPtr<int16_t> obj_steering_angle_rear(100, &SteeringRack::angleSlaveInt);


	void CAN_Enable()
	{
		HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_ERROR | CAN_IT_BUSOFF | CAN_IT_LAST_ERROR_CODE);
		HAL_CAN_Start(&hcan);
		
		can_rs.Off();
		
		return;
	}
	
	void CAN_Disable()
	{
		HAL_CAN_DeactivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING | CAN_IT_ERROR | CAN_IT_BUSOFF | CAN_IT_LAST_ERROR_CODE);
		HAL_CAN_Stop(&hcan);
		
		can_rs.On();
		
		return;
	}
	
	
	inline void Setup()
	{
		can_rs.Init();

		obj_turn_mode.SetTimerPeriod(100);

		uint16_t CAN_BASE_ID = 0x01A0;
		
		can_manager.AddObject(CAN_BASE_ID +  0, obj_block_info);
		can_manager.AddObject(CAN_BASE_ID +  1, obj_block_cfg);
		can_manager.AddObject(CAN_BASE_ID +  4, obj_turn_mode);
		can_manager.AddObject(CAN_BASE_ID +  5, obj_target_angle);
		can_manager.AddObject(CAN_BASE_ID +  6, obj_steering_angle_front);
		can_manager.AddObject(CAN_BASE_ID +  7, obj_steering_angle_rear);
		
		CAN_Enable();
		
		return;
	}
	
	inline void Loop(uint32_t &current_time)
	{
		can_manager.Processing();
		
		current_time = HAL_GetTick();
		return;
	}
}

IBlockInfoSender &BlockInfoSender = CANLib::obj_block_info;
