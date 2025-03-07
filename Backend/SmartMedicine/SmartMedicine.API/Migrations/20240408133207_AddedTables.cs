using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class AddedTables : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropForeignKey(
                name: "FK_Plate_PlateGroup_PlateGroupId",
                table: "Plate");

            migrationBuilder.DropForeignKey(
                name: "FK_PlateData_Plate_PlateId",
                table: "PlateData");

            migrationBuilder.DropForeignKey(
                name: "FK_PlateGroup_PlateGroupThreshold_ThresholdId",
                table: "PlateGroup");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateGroupThreshold",
                table: "PlateGroupThreshold");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateGroup",
                table: "PlateGroup");

            migrationBuilder.DropPrimaryKey(
                name: "PK_Plate",
                table: "Plate");

            migrationBuilder.RenameTable(
                name: "PlateGroupThreshold",
                newName: "PlateGroupThresholds");

            migrationBuilder.RenameTable(
                name: "PlateGroup",
                newName: "PlateGroups");

            migrationBuilder.RenameTable(
                name: "Plate",
                newName: "Plates");

            migrationBuilder.RenameIndex(
                name: "IX_PlateGroup_ThresholdId",
                table: "PlateGroups",
                newName: "IX_PlateGroups_ThresholdId");

            migrationBuilder.RenameIndex(
                name: "IX_Plate_PlateGroupId",
                table: "Plates",
                newName: "IX_Plates_PlateGroupId");

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateGroupThresholds",
                table: "PlateGroupThresholds",
                column: "Id");

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateGroups",
                table: "PlateGroups",
                column: "Id");

            migrationBuilder.AddPrimaryKey(
                name: "PK_Plates",
                table: "Plates",
                column: "Id");

            migrationBuilder.AddForeignKey(
                name: "FK_PlateData_Plates_PlateId",
                table: "PlateData",
                column: "PlateId",
                principalTable: "Plates",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);

            migrationBuilder.AddForeignKey(
                name: "FK_PlateGroups_PlateGroupThresholds_ThresholdId",
                table: "PlateGroups",
                column: "ThresholdId",
                principalTable: "PlateGroupThresholds",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);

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
                name: "FK_PlateData_Plates_PlateId",
                table: "PlateData");

            migrationBuilder.DropForeignKey(
                name: "FK_PlateGroups_PlateGroupThresholds_ThresholdId",
                table: "PlateGroups");

            migrationBuilder.DropForeignKey(
                name: "FK_Plates_PlateGroups_PlateGroupId",
                table: "Plates");

            migrationBuilder.DropPrimaryKey(
                name: "PK_Plates",
                table: "Plates");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateGroupThresholds",
                table: "PlateGroupThresholds");

            migrationBuilder.DropPrimaryKey(
                name: "PK_PlateGroups",
                table: "PlateGroups");

            migrationBuilder.RenameTable(
                name: "Plates",
                newName: "Plate");

            migrationBuilder.RenameTable(
                name: "PlateGroupThresholds",
                newName: "PlateGroupThreshold");

            migrationBuilder.RenameTable(
                name: "PlateGroups",
                newName: "PlateGroup");

            migrationBuilder.RenameIndex(
                name: "IX_Plates_PlateGroupId",
                table: "Plate",
                newName: "IX_Plate_PlateGroupId");

            migrationBuilder.RenameIndex(
                name: "IX_PlateGroups_ThresholdId",
                table: "PlateGroup",
                newName: "IX_PlateGroup_ThresholdId");

            migrationBuilder.AddPrimaryKey(
                name: "PK_Plate",
                table: "Plate",
                column: "Id");

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateGroupThreshold",
                table: "PlateGroupThreshold",
                column: "Id");

            migrationBuilder.AddPrimaryKey(
                name: "PK_PlateGroup",
                table: "PlateGroup",
                column: "Id");

            migrationBuilder.AddForeignKey(
                name: "FK_Plate_PlateGroup_PlateGroupId",
                table: "Plate",
                column: "PlateGroupId",
                principalTable: "PlateGroup",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);

            migrationBuilder.AddForeignKey(
                name: "FK_PlateData_Plate_PlateId",
                table: "PlateData",
                column: "PlateId",
                principalTable: "Plate",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);

            migrationBuilder.AddForeignKey(
                name: "FK_PlateGroup_PlateGroupThreshold_ThresholdId",
                table: "PlateGroup",
                column: "ThresholdId",
                principalTable: "PlateGroupThreshold",
                principalColumn: "Id",
                onDelete: ReferentialAction.Cascade);
        }
    }
}
