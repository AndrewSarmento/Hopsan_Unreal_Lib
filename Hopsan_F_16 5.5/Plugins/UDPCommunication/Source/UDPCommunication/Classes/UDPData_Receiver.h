// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Serialization/Archive.h"
#include "UDPData_Receiver.generated.h"

USTRUCT(BlueprintType)
struct FUDPData_Receiver {
    GENERATED_USTRUCT_BODY()
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Roll_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Pitch_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Yaw_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Longitude_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Latitude_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Altitude_m = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Elevator_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Rudder_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Aileron_L_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Aileron_R_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Landgear_Pos = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Alpha_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Beta_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Airspeed_kt = 0.0f;
    FUDPData_Receiver() {
    }
};

FORCEINLINE FArchive& operator<<(FArchive &Ar, FUDPData_Receiver &Structure)
{
    Ar << Structure.Roll_Deg;
    Ar << Structure.Pitch_Deg;
    Ar << Structure.Yaw_Deg;
    Ar << Structure.Longitude_Deg;
    Ar << Structure.Latitude_Deg;
    Ar << Structure.Altitude_m;
    Ar << Structure.Elevator_Deg;
    Ar << Structure.Rudder_Deg;
    Ar << Structure.Aileron_L_Deg;
    Ar << Structure.Aileron_R_Deg;
    Ar << Structure.Landgear_Pos;
    Ar << Structure.Alpha_Deg;
    Ar << Structure.Beta_Deg;
    Ar << Structure.Airspeed_kt;
    return Ar;
}

