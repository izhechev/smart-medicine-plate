using Microsoft.EntityFrameworkCore.Metadata;
using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class AddedRelations : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.CreateTable(
                name: "PlateGroupThreshold",
                columns: table => new
                {
                    Id = table.Column<int>(type: "int", nullable: false)
                        .Annotation("MySql:ValueGenerationStrategy", MySqlValueGenerationStrategy.IdentityColumn),
                    PlateGroupId = table.Column<int>(type: "int", nullable: false),
                    BatteryPercentageMin = table.Column<double>(type: "double", nullable: false),
                    BatteryPercentageMax = table.Column<double>(type: "double", nullable: false),
                    LightMin = table.Column<double>(type: "double", nullable: false),
                    LightMax = table.Column<double>(type: "double", nullable: false),
                    GForceMin = table.Column<double>(type: "double", nullable: false),
                    GForceMax = table.Column<double>(type: "double", nullable: false),
                    TemperatureMin = table.Column<double>(type: "double", nullable: false),
                    TemperatureMax = table.Column<double>(type: "double", nullable: false),
                    HumidityMin = table.Column<double>(type: "double", nullable: false),
                    HumidityMax = table.Column<double>(type: "double", nullable: false)
                },
                constraints: table =>
                {
                    table.PrimaryKey("PK_PlateGroupThreshold", x => x.Id);
                })
                .Annotation("MySql:CharSet", "utf8mb4");

            migrationBuilder.CreateTable(
                name: "PlateGroup",
                columns: table => new
                {
                    Id = table.Column<int>(type: "int", nullable: false)
                        .Annotation("MySql:ValueGenerationStrategy", MySqlValueGenerationStrategy.IdentityColumn),
                    ThresholdId = table.Column<int>(type: "int", nullable: false),
                    Name = table.Column<string>(type: "longtext", nullable: false)
                        .Annotation("MySql:CharSet", "utf8mb4"),
                    Description = table.Column<string>(type: "longtext", nullable: false)
                        .Annotation("MySql:CharSet", "utf8mb4")
                },
                constraints: table =>
                {
                    table.PrimaryKey("PK_PlateGroup", x => x.Id);
                    table.ForeignKey(
                        name: "FK_PlateGroup_PlateGroupThreshold_ThresholdId",
                        column: x => x.ThresholdId,
                        principalTable: "PlateGroupThreshold",
                        principalColumn: "Id",
                        onDelete: ReferentialAction.Cascade);
                })
                .Annotation("MySql:CharSet", "utf8mb4");

            migrationBuilder.CreateTable(
                name: "Plate",
                columns: table => new
                {
                    Id = table.Column<int>(type: "int", nullable: false)
                        .Annotation("MySql:ValueGenerationStrategy", MySqlValueGenerationStrategy.IdentityColumn),
                    PlateGroupId = table.Column<int>(type: "int", nullable: false),
                    IMEI = table.Column<string>(type: "longtext", nullable: false)
                        .Annotation("MySql:CharSet", "utf8mb4"),
                    Name = table.Column<string>(type: "longtext", nullable: false)
                        .Annotation("MySql:CharSet", "utf8mb4"),
                    Description = table.Column<string>(type: "longtext", nullable: false)
                        .Annotation("MySql:CharSet", "utf8mb4")
                },
                constraints: table =>
                {
                    table.PrimaryKey("PK_Plate", x => x.Id);
                    table.ForeignKey(
                        name: "FK_Plate_PlateGroup_PlateGroupId",
                        column: x => x.PlateGroupId,
                        principalTable: "PlateGroup",
                        principalColumn: "Id",
                        onDelete: ReferentialAction.Cascade);
                })
                .Annotation("MySql:CharSet", "utf8mb4");

            migrationBuilder.CreateTable(
                name: "PlateData",
                columns: table => new
                {
                    Id = table.Column<int>(type: "int", nullable: false)
                        .Annotation("MySql:ValueGenerationStrategy", MySqlValueGenerationStrategy.IdentityColumn),
                    PlateId = table.Column<int>(type: "int", nullable: false),
                    Time = table.Column<long>(type: "bigint", nullable: false),
                    BatteryPercentage = table.Column<double>(type: "double", nullable: false),
                    Light = table.Column<double>(type: "double", nullable: false),
                    GForce = table.Column<double>(type: "double", nullable: false),
                    Temperature = table.Column<double>(type: "double", nullable: false),
                    Humidity = table.Column<double>(type: "double", nullable: false),
                    BreachedThresholds = table.Column<int>(type: "int", nullable: false)
                },
                constraints: table =>
                {
                    table.PrimaryKey("PK_PlateData", x => x.Id);
                    table.ForeignKey(
                        name: "FK_PlateData_Plate_PlateId",
                        column: x => x.PlateId,
                        principalTable: "Plate",
                        principalColumn: "Id",
                        onDelete: ReferentialAction.Cascade);
                })
                .Annotation("MySql:CharSet", "utf8mb4");

            migrationBuilder.CreateIndex(
                name: "IX_Plate_PlateGroupId",
                table: "Plate",
                column: "PlateGroupId");

            migrationBuilder.CreateIndex(
                name: "IX_PlateData_PlateId",
                table: "PlateData",
                column: "PlateId");

            migrationBuilder.CreateIndex(
                name: "IX_PlateGroup_ThresholdId",
                table: "PlateGroup",
                column: "ThresholdId",
                unique: true);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropTable(
                name: "PlateData");

            migrationBuilder.DropTable(
                name: "Plate");

            migrationBuilder.DropTable(
                name: "PlateGroup");

            migrationBuilder.DropTable(
                name: "PlateGroupThreshold");
        }
    }
}
