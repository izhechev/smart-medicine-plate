FROM mcr.microsoft.com/dotnet/runtime:8.0 AS base
USER $APP_UID
WORKDIR /app

FROM mcr.microsoft.com/dotnet/sdk:8.0 AS build
ARG BUILD_CONFIGURATION=Release
WORKDIR /src
COPY ["SmartMedicine.CoAPClient/SmartMedicine.CoAPClient.csproj", "SmartMedicine.CoAPClient/"]
RUN dotnet restore "SmartMedicine.CoAPClient/SmartMedicine.CoAPClient.csproj"
COPY . .
WORKDIR "/src/SmartMedicine.CoAPClient"
RUN dotnet build "SmartMedicine.CoAPClient.csproj" -c $BUILD_CONFIGURATION -o /app/build

FROM build AS publish
ARG BUILD_CONFIGURATION=Release
RUN dotnet publish "SmartMedicine.CoAPClient.csproj" -c $BUILD_CONFIGURATION -o /app/publish /p:UseAppHost=false

FROM base AS final
WORKDIR /app
COPY --from=publish /app/publish .
ENTRYPOINT ["dotnet", "SmartMedicine.CoAPClient.dll"]
