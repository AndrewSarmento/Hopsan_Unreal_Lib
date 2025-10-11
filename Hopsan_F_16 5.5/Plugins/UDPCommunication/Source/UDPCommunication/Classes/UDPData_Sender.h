// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Serialization/Archive.h"
#include "UDPData_Sender.generated.h"

USTRUCT(BlueprintType)
struct FUDPData_Sender {
    GENERATED_USTRUCT_BODY()
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Windheading_Deg = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Windspeed_kt = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Cmdelevator_Rad = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Cmdaileron_Rad = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Cmdrudder_Rad = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float Cmdthrottle_Norm = 0.0f;
    UPROPERTY(EditAnyWhere, BlueprintReadWrite, Category = "UDPCommunication")
        float GroundDistance_m = 0.0f;
    FUDPData_Sender() {
    }
};


FORCEINLINE FArchive& operator<<(FArchive &Ar, FUDPData_Sender &Structure)
{
    Ar << Structure.Windheading_Deg;
    Ar << Structure.Windspeed_kt;
    Ar << Structure.Cmdelevator_Rad;
    Ar << Structure.Cmdaileron_Rad;
    Ar << Structure.Cmdrudder_Rad;
    Ar << Structure.Cmdthrottle_Norm;
    Ar << Structure.GroundDistance_m;
    return Ar;
}

