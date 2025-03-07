using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class MadeGroupRequiredTest : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates");

            migrationBuilder.AlterColumn<int>(
                name: "PlateGroupId",
                table: "Plates",
                type: "int",
                nullable: false,
                defaultValue: 0,
                oldClrType: typeof(int),
                oldType: "int",
                oldNullable: true);

            migrationBuilder.AddForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates",
                column: "PlateGroupId",
                principalTable: "PlateGroups",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates");

            migrationBuilder.AlterColumn<int>(
                name: "PlateGroupId",
                table: "Plates",
                type: "int",
                nullable: true,
                oldClrType: typeof(int),
                oldType: "int");

            migrationBuilder.AddForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates",
                column: "PlateGroupId",
                principalTable: "PlateGroups",
                principalColumn: "Id",
                onDelete: ReferentialAction.SetNull);
        }
    }
}
