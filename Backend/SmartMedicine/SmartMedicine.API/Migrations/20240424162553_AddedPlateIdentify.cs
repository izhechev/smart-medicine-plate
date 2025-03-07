using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class AddedPlateIdentify : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_PlateMessage_Plates_PlateId",
                table: "PlateMessage");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateMessage",
                table: "PlateMessage");

            migrationBuilder.RenameTable(
                name: "PlateMessage",
                newName: "PlateMessages");

            migrationBuilder.RenameIndex(
                name: "IX_PlateMessage_PlateId",
                table: "PlateMessages",
                newName: "IX_PlateMessages_PlateId");

            migrationBuilder.AlterColumn<int>(
                name: "PlateGroupId",
                table: "Plates",
                type: "int",
                nullable: true,
                oldClrType: typeof(int),
                oldType: "int");

            migrationBuilder.AddColumn<bool>(
                name: "Identify",
                table: "Plates",
                type: "tinyint(1)",
                nullable: false,
                defaultValue: false);

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateMessages",
                table: "PlateMessages",
                column: "Id");

            migrationBuilder.CreateTable(
                name: "RoleUser",
                columns: table => new
                {
                    RolesId = table.Column<int>(type: "int", nullable: false),
                    UsersId = table.Column<int>(type: "int", nullable: false)
                },
                constraints: table =>
                {
                    table.PrimaryKey("PK_RoleUser", x => new { x.RolesId, x.UsersId });
                    table.ForeignKey(
                        name: "FK_RoleUser_Roles_RolesId",
                        column: x => x.RolesId,
                        principalTable: "Roles",
                        principalColumn: "Id",
                        onDelete: ReferentialAction.Cascade);
                    table.ForeignKey(
                        name: "FK_RoleUser_Users_UsersId",
                        column: x => x.UsersId,
                        principalTable: "Users",
                        principalColumn: "Id",
                        onDelete: ReferentialAction.Cascade);
                })
                .Annotation("MySql:CharSet", "utf8mb4");

            migrationBuilder.CreateIndex(
                name: "IX_RoleUser_UsersId",
                table: "RoleUser",
                column: "UsersId");

            migrationBuilder.AddForeignKey(
                name: "FK_PlateMessages_Plates_PlateId",
                table: "PlateMessages",
                column: "PlateId",
                principalTable: "Plates",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_PlateMessages_Plates_PlateId",
                table: "PlateMessages");

            migrationBuilder.DropTable(
                name: "RoleUser");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateMessages",
                table: "PlateMessages");

            migrationBuilder.DropColumn(
                name: "Identify",
                table: "Plates");

            migrationBuilder.RenameTable(
                name: "PlateMessages",
                newName: "PlateMessage");

            migrationBuilder.RenameIndex(
                name: "IX_PlateMessages_PlateId",
                table: "PlateMessage",
                newName: "IX_PlateMessage_PlateId");

            migrationBuilder.AlterColumn<int>(
                name: "PlateGroupId",
                table: "Plates",
                type: "int",
                nullable: false,
                defaultValue: 0,
                oldClrType: typeof(int),
                oldType: "int",
                oldNullable: true);

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateMessage",
                table: "PlateMessage",
                column: "Id");

            migrationBuilder.AddForeignKey(
                name: "FK_PlateMessage_Plates_PlateId",
                table: "PlateMessage",
                column: "PlateId",
                principalTable: "Plates",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }
    }
}
