using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class MadeGroupOptional : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates");

            migrationBuilder.DropColumn(
                name: "Discriminator",
                table: "UserRoles");

            migrationBuilder.AddForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates",
                column: "PlateGroupId",
                principalTable: "PlateGroups",
                principalColumn: "Id",
                onDelete: ReferentialAction.SetNull);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates");

            migrationBuilder.AddColumn<string>(
                name: "Discriminator",
                table: "UserRoles",
                type: "varchar(21)",
                maxLength: 21,
                nullable: false,
                defaultValue: "")
                .Annotation("MySql:CharSet", "utf8mb4");

            migrationBuilder.AddForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates",
                column: "PlateGroupId",
                principalTable: "PlateGroups",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }
    }
}
