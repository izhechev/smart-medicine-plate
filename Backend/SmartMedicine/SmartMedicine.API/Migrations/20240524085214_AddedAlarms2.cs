using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class AddedAlarms2 : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_PlateAlarm_Plates_PlateId",
                table: "PlateAlarm");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateAlarm",
                table: "PlateAlarm");

            migrationBuilder.RenameTable(
                name: "PlateAlarm",
                newName: "PlateAlarms");

            migrationBuilder.RenameIndex(
                name: "IX_PlateAlarm_PlateId",
                table: "PlateAlarms",
                newName: "IX_PlateAlarms_PlateId");

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateAlarms",
                table: "PlateAlarms",
                column: "Id");

            migrationBuilder.AddForeignKey(
                name: "FK_PlateAlarms_Plates_PlateId",
                table: "PlateAlarms",
                column: "PlateId",
                principalTable: "Plates",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_PlateAlarms_Plates_PlateId",
                table: "PlateAlarms");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateAlarms",
                table: "PlateAlarms");

            migrationBuilder.RenameTable(
                name: "PlateAlarms",
                newName: "PlateAlarm");

            migrationBuilder.RenameIndex(
                name: "IX_PlateAlarms_PlateId",
                table: "PlateAlarm",
                newName: "IX_PlateAlarm_PlateId");

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateAlarm",
                table: "PlateAlarm",
                column: "Id");

            migrationBuilder.AddForeignKey(
                name: "FK_PlateAlarm_Plates_PlateId",
                table: "PlateAlarm",
                column: "PlateId",
                principalTable: "Plates",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }
    }
}
